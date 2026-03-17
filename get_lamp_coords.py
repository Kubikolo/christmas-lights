import pandas as pd
import numpy as np

H_MAX = 100

df = pd.read_csv('image_coords.csv')

x_cols = ['x_0', 'x_90', 'x_180', 'x_270']
y_cols = ['y_0', 'y_90', 'y_180', 'y_270']
theta_cols = ['theta_0', 'theta_90', 'theta_180', 'theta_270']

# rescaling
y_max = np.max(df[y_cols].max())

df[y_cols] = y_max - df[y_cols]

y_min = np.min(df[y_cols].min())
y_max = np.max(df[y_cols].max())

df[y_cols] -= y_min
df[y_cols] *= H_MAX / (y_max - y_min)


df['z'] = df[y_cols].mean(axis=1)

df['ax'] = df[x_cols].mean(axis=1)
df['r'] = (df[x_cols].sub(df['ax'], axis=0).abs()).max(axis=1)

angles = ['0', '90', '180', '270']
for angle in angles:
    theta_angle = f'theta_{angle}'
    x_angle = f'x_{angle}'
    y_angle = f'y_{angle}'
    y_opp = f'y_{(int(angle)+180)%360}'

    df[theta_angle] = np.arcsin((df[x_angle].sub(df['ax'], axis=0))/df['r'])

    for idx, row in df.iterrows():
        if row[x_angle] < row['ax'] and row[y_angle] >= row[y_opp]:
            df.at[idx, theta_angle] = row[theta_angle] + 2*np.pi

        if row[y_angle] < row[y_opp]:
            df.at[idx, theta_angle] = np.pi - row[theta_angle]

    df[theta_angle] = np.mod(df[theta_angle] + int(angle)*np.pi/180, 2*np.pi)

df["theta"] = df[theta_cols].median(axis=1)

x = df['r'] * np.cos(df['theta'])
y = df['r'] * np.sin(df['theta'])
z = df['z']

# tilt parameters
tilt = np.deg2rad(20)        # amount of tilt
azimuth = np.deg2rad(-90)    # direction of tilt (change this!)

# rotate around Z to align tilt direction
x1 =  x * np.cos(azimuth) + y * np.sin(azimuth)
y1 = -x * np.sin(azimuth) + y * np.cos(azimuth)
z1 = z

# rotate around X to apply tilt
y2 = y1 * np.cos(tilt) - z1 * np.sin(tilt)
z2 = y1 * np.sin(tilt) + z1 * np.cos(tilt)

# new "vertical" coordinate
df['z_rot'] = z2

df = df.drop(columns=x_cols+y_cols+theta_cols+['ax'])
df = df.sort_values('z_rot')

print(','.join(df['i'].astype(str)))

# print(df.head(100))

# df[["r"]].hist(bins=25, figsize=(10, 4))
# import matplotlib.pyplot as plt
# plt.show()