#!/usr/bin/env python3
import sys
from rosbag2_py import SequentialReader, StorageOptions, ConverterOptions

def main():
    if len(sys.argv) < 2:
        print('用法: read_bag.py <bag文件路径>')
        return
    bag_path = sys.argv[1]
    storage_options = StorageOptions(uri=bag_path, storage_id='sqlite3')
    converter_options = ConverterOptions('', '')
    reader = SequentialReader()
    reader.open(storage_options, converter_options)
    while reader.has_next():
        topic, data, t, info = reader.read_next()
        print(f'topic: {topic}, timestamp: {t}')

if __name__ == '__main__':
    main() 