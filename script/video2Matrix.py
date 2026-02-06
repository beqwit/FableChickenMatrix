import cv2
import numpy as np

WIDTH, HEIGHT = 48, 36
video = cv2.VideoCapture('bad_apple.mp4')
frames_data = []

while True:
    ret, frame = video.read()
    if not ret: break
    
    frame = cv2.resize(frame, (WIDTH, HEIGHT))
    gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
    _, binary = cv2.threshold(gray, 127, 1, cv2.THRESH_BINARY)
    
    frames_data.append(binary.flatten())

with open("bad_apple_data.h", "w") as f:
    f.write(f"unsigned char bad_apple_frames[][{WIDTH * HEIGHT}] = {{\n")
    for frame in frames_data:
        f.write("{" + ",".join(map(str, frame)) + "},\n")
    f.write("};")