#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist
from sensor_msgs.msg import LaserScan
from nav_msgs.msg import Odometry
import math

class RobotController(Node):
    def __init__(self):
        super().__init__('robot_controller')
        
        # 创建发布器和订阅器
        self.cmd_vel_pub = self.create_publisher(Twist, '/diff_drive_controller/cmd_vel_unstamped', 10)
        self.scan_sub = self.create_subscription(LaserScan, '/scan', self.scan_callback, 10)
        self.odom_sub = self.create_subscription(Odometry, '/diff_drive_controller/odom', self.odom_callback, 10)
        
        # 创建定时器
        self.timer = self.create_timer(0.1, self.control_loop)
        
        # 机器人状态
        self.scan_data = None
        self.odom_data = None
        self.obstacle_detected = False
        
        # 控制参数
        self.base_speed = 0.3
        self.turn_speed = 0.5
        self.safety_distance = 0.5
        
        self.get_logger().info('RobotController initialized')
    
    def scan_callback(self, msg):
        """处理激光雷达数据"""
        self.scan_data = msg
        
        # 检查前方是否有障碍物
        if self.scan_data:
            front_scan = self.scan_data.ranges[len(self.scan_data.ranges)//2 - 10:len(self.scan_data.ranges)//2 + 10]
            min_distance = min(front_scan)
            self.obstacle_detected = min_distance < self.safety_distance
    
    def odom_callback(self, msg):
        """处理里程计数据"""
        self.odom_data = msg
    
    def control_loop(self):
        """主控制循环"""
        cmd_vel = Twist()
        
        if self.obstacle_detected:
            # 检测到障碍物，停止并转向
            cmd_vel.linear.x = 0.0
            cmd_vel.angular.z = self.turn_speed
            self.get_logger().warn('Obstacle detected! Turning...')
        else:
            # 无障碍物，直线前进
            cmd_vel.linear.x = self.base_speed
            cmd_vel.angular.z = 0.0
        
        self.cmd_vel_pub.publish(cmd_vel)
    
    def get_robot_position(self):
        """获取机器人位置"""
        if self.odom_data:
            return (
                self.odom_data.pose.pose.position.x,
                self.odom_data.pose.pose.position.y
            )
        return None
    
    def get_robot_orientation(self):
        """获取机器人朝向"""
        if self.odom_data:
            # 从四元数转换为欧拉角
            q = self.odom_data.pose.pose.orientation
            # 简化的四元数到欧拉角转换（只计算yaw）
            yaw = math.atan2(2.0 * (q.w * q.z + q.x * q.y), 1.0 - 2.0 * (q.y * q.y + q.z * q.z))
            return yaw
        return None

def main(args=None):
    rclpy.init(args=args)
    controller = RobotController()
    
    try:
        rclpy.spin(controller)
    except KeyboardInterrupt:
        pass
    finally:
        # 停止机器人
        stop_cmd = Twist()
        controller.cmd_vel_pub.publish(stop_cmd)
        controller.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main() 