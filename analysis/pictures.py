import cv2
import threading

class CameraReader:
    def __init__(self, src=0):
        self.cap = cv2.VideoCapture(src)
        self.lock = threading.Lock()
        self.frame = None
        self.stopped = False

        self.thread = threading.Thread(target=self.update, daemon=True)
        self.thread.start()

    def update(self):
        while not self.stopped:
            ret, frame = self.cap.read()
            if not ret:
                continue

            with self.lock:
                self.frame = frame

    def get_frame(self):
        with self.lock:
            return None if self.frame is None else self.frame.copy()

    def stop(self):
        self.stopped = True
        self.thread.join()
        self.cap.release()

def wait_for_response(arduino, seq):
    line = arduino.readline()
    ack = line.decode('utf-8').strip()
    if ack[:11] != "Turned on: ":
        return False
    ack = int(ack[11:])
    if seq != ack:
        return False
    return True

def send_request(arduino, seq):
    arduino.write(f"Request: {seq}\r\n".encode('utf-8'))

def take_picture(cam):

    ret, frame = cam.read()

    if ret:
        return frame
    else:
        return None

    cam.release() 

def save_picture(angle, frame, i):
    print(cv2.imwrite(f'tree_2025/{angle}deg/image_{i}.jpg', frame))

