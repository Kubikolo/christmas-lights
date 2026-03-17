from analysis.pictures import send_request, wait_for_response, save_picture, CameraReader
import serial
import time

arduino = serial.Serial(port='COM5', baudrate=9600, timeout=.1)
cam = CameraReader(src='http://192.168.1.20:4747/video')
angle = 270

# REMEBER TO MARK THE ANGLES BEFORE HAND
# AND ALSO MAKE SURE THE TREE TRUNK IS IN THE SAME POSITION
# ALSO LOWER THE EXPOSURE

i = 0
while i < 77:
    send_request(arduino, i)
    if not wait_for_response(arduino, i):
        continue
    print(f"NOW LED: {i}")
    time.sleep(1)
    frame = cam.get_frame()
    if frame is not None:
        save_picture(angle, frame, i)
    else:
        print("Camera error. Exiting...")
        break
    i += 1

send_request(arduino, -1)
cam.stop()