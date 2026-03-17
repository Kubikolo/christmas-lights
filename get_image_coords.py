from analysis.image import *
from skimage import io
import pandas as pd

rotations = ['0', '90', '180', '270']

data = []

for i in range(77):
    print(i)
    row = {'i': i}
    
    for rot in rotations:
        img_path = f'tree_2025_cropped/{rot}deg/image_{i}.jpg'
        img = io.imread(img_path)
        x, y = get_lamp_coords(img)
            
        row[f'x_{rot}'] = x
        row[f'y_{rot}'] = y
    
    data.append(row)
    print(i)

df = pd.DataFrame(data)

df.to_csv('image_coords.csv', index=False)
