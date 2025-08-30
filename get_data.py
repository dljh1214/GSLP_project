import serial
import time
def get_d():
    arduino = serial.Serial(port='COM3', baudrate=9600, timeout=1)
    time.sleep(2)

    data_list = []
    while True:
        if arduino.in_waiting:
            count_line = arduino.readline().decode().strip()
            try:
                data_count = int(count_line)
                break
            except ValueError:
                print(f"정수가 아님: '{count_line}', 다시 시도 중...")
    for i in range(data_count):
        if arduino.in_waiting:
            line = arduino.readline().decode().strip()
            try:
                parts = line.split(",")
                if len(parts) == 4:
                    direction = int(parts[3])
                    data_list.append(direction)
            except ValueError:
                print("데이터 파싱 실패:", line)

    arduino.close()
    return data_list


