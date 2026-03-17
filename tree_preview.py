import pygame
import math

class Renderer:
    def __init__(self, width, height):
        pygame.init()
        
        self.width = width
        self.height = height
        
        self.screen = pygame.display.set_mode((width, height))
        
        self.status = []
        self.coords = []
        
        self.load_lamps()
        
        self.fov = 7
        self.cam_r = 12
        self.cam_theta = 0
        self.cam_z = 25
        
        # in cartesian
        self.eye_coords = (40, 0, 25)
        
        # Ax + By = 1
        self.cam_plane = (1/35, 0)
        
        self.recalculate_cam()
        
        self.effect_progress = 0
    
    def load_lamps(self):
        with open(r'./coords_test.txt', 'r') as f:
            for line in f.readlines():
                idx, r, theta, z = line[:-1].split(' ')
                self.coords.append((float(r), float(theta), float(z)))
                self.status.append((255, 255, 255))
    
    def get_cam_coords(self, r, theta, z):
        x = r * math.cos(theta)
        y = r * math.sin(theta)
        
        A = self.cam_plane[0]
        B = self.cam_plane[1]
        
        xe = self.eye_coords[0]
        ye = self.eye_coords[1]
        ze = self.eye_coords[2]
        
        t = (1 - A*x - B*y)/(A*xe-A*x+B*ye-B*y)
        
        x_cross = x + (xe-x)*t
        y_cross = y + (ye-y)*t
        z_cross = z + (ze-z)*t
        
        cam_x = self.cam_r * math.cos(self.cam_theta)
        cam_y = self.cam_r * math.sin(self.cam_theta)
        
        x_final = math.dist((cam_x, cam_y), (x_cross, y_cross)) * math.copysign(1, cam_x*y_cross-x_cross*cam_y)
        y_final = z_cross - self.cam_z
        
        # print(x_final, y_final)
        
        return self.cam_to_screen(x_final, y_final)
    
    def cam_to_screen(self, x, y):
        zoom = 30
        x *= zoom
        y *= zoom
        
        x += self.width/2
        y *= -1
        y += self.height/2
        
        return x, y

    def cyl_to_cart(self, r, theta, z):
        return r*math.cos(theta), r*math.sin(theta), z
    
    def rotate_cam(self, dt, dir):
        SPEED = math.pi/8
        
        da = SPEED * dt/1000 * dir

        self.cam_theta += da
        
        self.recalculate_cam()
    
    def closer_cam(self, dt, dir):
        SPEED = 4
        
        ds = SPEED * dt/1000 * dir
        
        self.cam_r -= ds
        
        self.recalculate_cam()
    
    def change_fov(self, dt, dir):
        SPEED = 3
        
        df = SPEED * dt/1000 * dir
        
        self.fov -= df
        
        self.recalculate_cam()
    
    def change_z(self, dt, dir):
        SPEED = 2
        
        dz = SPEED * dt/1000 * dir
        
        self.cam_z += dz
        
        self.recalculate_cam()
        
    
    def recalculate_cam(self):
        if self.cam_theta >= 2*math.pi:
            self.cam_theta -= 2*math.pi
            
        self.eye_coords = ((self.cam_r+self.fov)*math.cos(self.cam_theta), 
                           (self.cam_r+self.fov)*math.sin(self.cam_theta),
                           self.cam_z)
        
        A = math.cos(self.cam_theta) / self.cam_r
        B = math.sin(self.cam_theta) / self.cam_r
        
        self.cam_plane = (A, B)
        
        # print(self.fov, self.cam_r, self.cam_theta, self.cam_z)
           
    def run(self):
        clock = pygame.time.Clock()
        done = False
        
        while not done:
            dt = clock.tick(60)
            
            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    done = True
            
            keys = pygame.key.get_pressed()
            if keys[pygame.K_LEFT]:
                self.rotate_cam(dt, -1)
            elif keys[pygame.K_RIGHT]:
                self.rotate_cam(dt, 1)
            elif keys[pygame.K_UP]:
                self.closer_cam(dt, 1)
            elif keys[pygame.K_DOWN]:
                self.closer_cam(dt, -1)
            elif keys[pygame.K_EQUALS]:
                self.change_fov(dt, -1)
            elif keys[pygame.K_MINUS]:
                self.change_fov(dt, 1)
            elif keys[pygame.K_w]:
                self.change_z(dt, 1)
            elif keys[pygame.K_s]:
                self.change_z(dt, -1)
        
            self.screen.fill((0, 0, 0))
            
            self.effect_progress = 0
            
            for lamp, color in zip(self.coords, self.status):
                cart = self.cyl_to_cart(*lamp)
                pygame.draw.circle(self.screen, color, self.get_cam_coords(*lamp), 100/math.dist(self.eye_coords, cart))

            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    render = Renderer(800, 600)
    render.run()