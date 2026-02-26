#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist
from sensor_msgs.msg import LaserScan
import numpy as np

class ObstacleAvoider(Node):
    def __init__(self):
        super().__init__('obstacle_avoider')
        
        # 创建发布器和订阅器
        self.cmd_vel_pub = self.create_publisher(Twist, '/diff_drive_controller/cmd_vel_unstamped', 10)
        self.scan_sub = self.create_subscription(LaserScan, '/scan', self.scan_callback, 10)
        
        # 创建定时器
        self.timer = self.create_timer(0.1, self.control_loop)
        
        # 传感器数据
        self.scan_data = None
        
        # 避障参数
        self.safety_distance = 0.5
        self.obstacle_threshold = 0.3
        self.base_speed = 0.3
        self.turn_speed = 0.5
        self.max_speed = 1.0
        
        # 状态机
        self.state = 'FORWARD'  # FORWARD, TURN_LEFT, TURN_RIGHT, STOP
        
        self.get_logger().info('ObstacleAvoider initialized')
    
    def scan_callback(self, msg):
        """处理激光雷达数据"""
        self.scan_data = msg
    
    def analyze_scan_data(self):
        """分析激光雷达数据"""
        if not self.scan_data:
            return None
        
        # 将激光雷达数据转换为numpy数组
        ranges = np.array(self.scan_data.ranges)
        
        # 处理无效数据
        ranges[ranges < self.scan_data.range_min] = float('inf')
        ranges[ranges > self.scan_data.range_max] = float('inf')
        
        # 定义区域
        front_indices = range(len(ranges)//2 - 20, len(ranges)//2 + 20)
        left_indices = range(len(ranges)//4 - 10, len(ranges)//4 + 10)
        right_indices = range(3*len(ranges)//4 - 10, 3*len(ranges)//4 + 10)
        
        # 计算各区域的最小距离
        front_min = np.min(ranges[front_indices]) if len(front_indices) > 0 else float('inf')
        left_min = np.min(ranges[left_indices]) if len(left_indices) > 0 else float('inf')
        right_min = np.min(ranges[right_indices]) if len(right_indices) > 0 else float('inf')
        
        return {
            'front': front_min,
            'left': left_min,
            'right': right_min,
            'all_ranges': ranges
        }
    
    def control_loop(self):
        """主控制循环"""
        analysis = self.analyze_scan_data()
        if not analysis:
            return
        
        cmd_vel = Twist()
        
        # 状态机逻辑
        if self.state == 'FORWARD':
            if analysis['front'] < self.safety_distance:
                # 前方有障碍物，停止
                self.state = 'STOP'
                cmd_vel.linear.x = 0.0
                cmd_vel.angular.z = 0.0
                self.get_logger().warn('Obstacle ahead! Stopping...')
            elif analysis['left'] < self.obstacle_threshold:
                # 左侧有障碍物，右转
                self.state = 'TURN_RIGHT'
                cmd_vel.linear.x = self.base_speed * 0.5
                cmd_vel.angular.z = -self.turn_speed * 0.5
                self.get_logger().info('Left obstacle detected, turning right...')
            elif analysis['right'] < self.obstacle_threshold:
                # 右侧有障碍物，左转
                self.state = 'TURN_LEFT'
                cmd_vel.linear.x = self.base_speed * 0.5
                cmd_vel.angular.z = self.turn_speed * 0.5
                self.get_logger().info('Right obstacle detected, turning left...')
            else:
                # 无障碍物，直线前进
                cmd_vel.linear.x = self.base_speed
                cmd_vel.angular.z = 0.0
        
        elif self.state == 'STOP':
            # 停止状态，决定转向方向
            if analysis['left'] > analysis['right']:
                self.state = 'TURN_LEFT'
                cmd_vel.linear.x = 0.0
                cmd_vel.angular.z = self.turn_speed
                self.get_logger().info('Turning left to avoid obstacle...')
            else:
                self.state = 'TURN_RIGHT'
                cmd_vel.linear.x = 0.0
                cmd_vel.angular.z = -self.turn_speed
                self.get_logger().info('Turning right to avoid obstacle...')
        
        elif self.state == 'TURN_LEFT':
            if analysis['front'] > self.safety_distance and analysis['left'] > self.obstacle_threshold:
                # 转向完成，恢复前进
                self.state = 'FORWARD'
                cmd_vel.linear.x = self.base_speed
                cmd_vel.angular.z = 0.0
                self.get_logger().info('Turn completed, resuming forward motion...')
            else:
                # 继续左转
                cmd_vel.linear.x = 0.0
                cmd_vel.angular.z = self.turn_speed
        
        elif self.state == 'TURN_RIGHT':
            if analysis['front'] > self.safety_distance and analysis['right'] > self.obstacle_threshold:
                # 转向完成，恢复前进
                self.state = 'FORWARD'
                cmd_vel.linear.x = self.base_speed
                cmd_vel.angular.z = 0.0
                self.get_logger().info('Turn completed, resuming forward motion...')
            else:
                # 继续右转
                cmd_vel.linear.x = 0.0
                cmd_vel.angular.z = -self.turn_speed
        
        # 发布速度命令
        self.cmd_vel_pub.publish(cmd_vel)
    
    def find_best_direction(self, ranges):
        """找到最佳前进方向"""
        if len(ranges) == 0:
            return 0
        
        # 找到最大距离的方向
        max_range = np.max(ranges)
        max_index = np.argmax(ranges)
        
        # 转换为角度
        angle_increment = self.scan_data.angle_increment
        angle_min = self.scan_data.angle_min
        best_angle = angle_min + max_index * angle_increment
        
        return best_angle
    
    def smooth_control(self, target_linear, target_angular):
        """平滑控制输出"""
        # 简单的速度限制
        linear_x = np.clip(target_linear, -self.max_speed, self.max_speed)
        angular_z = np.clip(target_angular, -self.max_speed, self.max_speed)
        
        return linear_x, angular_z

def main(args=None):
    rclpy.init(args=args)
    avoider = ObstacleAvoider()
    
    try:
        rclpy.spin(avoider)
    except KeyboardInterrupt:
        pass
    finally:
        # 停止机器人
        stop_cmd = Twist()
        avoider.cmd_vel_pub.publish(stop_cmd)
        avoider.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main() 