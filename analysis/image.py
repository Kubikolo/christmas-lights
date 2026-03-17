from skimage.filters import threshold_otsu
from skimage.color import rgb2gray
from skimage import data, measure
from skimage.transform import rotate
from skimage.util import crop
import matplotlib.pyplot as plt
import numpy as np
from scipy.ndimage import center_of_mass

def get_binary(image):
    mask = np.max(image)
    return image >= mask

def get_largest_component(binary):
    labels = measure.label(binary, connectivity=2)
    sizes = np.bincount(labels.ravel())[1:]
    largest_label = sizes.argmax() + 1
    largest_component = (labels == largest_label)
    return largest_component

def transform_old_image(img):
    img = rotate(img, 270)
    img = crop(img, ((0, 280), (200, 180), (0,0)), copy=True)
    import matplotlib.pyplot as plt
    plt.imshow(img)
    plt.show()
    gray = rgb2gray(img)
    return gray

def get_center_of_mass(component):
    cy, cx = center_of_mass(component)
    return cx, cy

def get_lamp_coords(img):
    gray = transform_new_image(img)
    binary = get_binary(gray)
    largest_component = get_largest_component(binary)
    cx, cy = get_center_of_mass(largest_component)
    return cx, cy

def transform_new_image(img):
    gray = rgb2gray(img)
    return gray

def trim_zeros(arr):
    nz = np.argwhere(arr != 0)

    if nz.size == 0:
        return arr[:0, :0]

    rmin, cmin = nz.min(axis=0)
    rmax, cmax = nz.max(axis=0)

    return arr[rmin:rmax+1, cmin:cmax+1]