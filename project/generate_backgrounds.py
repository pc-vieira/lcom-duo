import math
import random

def generate_menu_background(width=200, height=150):
    colors = {
        ' ': 'None',
        '.': '#0d0514', # Deep Indigo (almost black)
        'd': '#1a0d2b', # Dark Purple
        'p': '#2e184a', # Medium Purple
        'r': '#5e1914', # Dark Red
        'o': '#9e311b', # Orange-Red
        'y': '#d95a18', # Bright Orange
        'g': '#f2a632', # Gold/Yellow
        'b': '#133575', # Dark Blue
        'c': '#1e5fba', # Medium Blue
        'w': '#3b92d8', # Cyan/Light Blue
        'a': '#6ac3ec', # Aqua/Light Cyan
        's': '#4d3a5c', # Stone Gray-Purple
        'S': '#69537c', # Light Stone Gray-Purple
        'k': '#110c18', # Black silhouette
    }
    
    grid = [['.' for _ in range(width)] for _ in range(height)]
    
    for y in range(height):
        for x in range(width):
            dx = x - 100
            
            if y < 40:
                grid[y][x] = '.'
            elif y < 70:
                grid[y][x] = 'd'
            elif y < 100:
                grid[y][x] = 'p'
            else:
                grid[y][x] = 's'
                
            if x < 100:
                dist_to_bottom_left = math.sqrt(x*x + (height - y)*(height - y))
                if dist_to_bottom_left < 70:
                    grid[y][x] = 'g'
                elif dist_to_bottom_left < 100:
                    grid[y][x] = 'y'
                elif dist_to_bottom_left < 125:
                    grid[y][x] = 'o'
                elif dist_to_bottom_left < 150:
                    grid[y][x] = 'r'
            else:
                rx = width - x
                dist_to_bottom_right = math.sqrt(rx*rx + (height - y)*(height - y))
                if dist_to_bottom_right < 70:
                    grid[y][x] = 'a'
                elif dist_to_bottom_right < 100:
                    grid[y][x] = 'w'
                elif dist_to_bottom_right < 125:
                    grid[y][x] = 'c'
                elif dist_to_bottom_right < 150:
                    grid[y][x] = 'b'
                    
    random.seed(42)
    for _ in range(35):
        sx = random.randint(0, width - 1)
        sy = random.randint(0, 50)
        grid[sy][sx] = 'a' if sx > 100 else 'g'
        
    for y in range(height):
        for x in range(width):
            if 15 <= x <= 35 and y >= 30:
                if y % 30 == 0 or x == 15 or x == 35:
                    grid[y][x] = 'k'
                else:
                    grid[y][x] = 's' if (x + y) % 3 != 0 else 'S'
            if 165 <= x <= 185 and y >= 30:
                if y % 30 == 0 or x == 165 or x == 185:
                    grid[y][x] = 'k'
                else:
                    grid[y][x] = 's' if (x + y) % 3 != 0 else 'S'
                    
            dx = x - 100
            dy = y - 30
            dist_arch = math.sqrt(dx*dx + dy*dy)
            if 65 <= dist_arch <= 80 and y <= 35:
                grid[y][x] = 'k'
            elif 55 <= dist_arch < 65 and y <= 30:
                grid[y][x] = 's' if (x + y) % 2 == 0 else 'S'
                
            if y >= 138:
                grid[y][x] = 'k'
                
    for _ in range(8):
        ex = random.randint(40, 90)
        ey = random.randint(60, 130)
        grid[ey][ex] = 'g'
        if ey+1 < height: grid[ey+1][ex] = 'y'
        
        bx = random.randint(110, 160)
        by = random.randint(60, 130)
        grid[by][bx] = 'a'
        if by+1 < height: grid[by+1][bx] = 'w'

    xpm_lines = []
    xpm_lines.append(f"{width} {height} {len(colors)} 1")
    for key, val in colors.items():
        xpm_lines.append(f"{key} c {val}")
        
    for row in grid:
        xpm_lines.append("".join(row))
        
    return xpm_lines

def generate_gameplay_background(width=64, height=64):
    colors = {
        ' ': 'None',
        '.': '#141118', # Deep Dark Gray/Black (Mortar)
        'B': '#25212b', # Dark Brick Base
        'M': '#312d38', # Medium Brick
        'L': '#3e3947', # Light Brick Highlight
    }
    
    grid = [['B' for _ in range(width)] for _ in range(height)]
    
    for y in range(height):
        if y % 16 == 0 or y % 16 == 15:
            for x in range(width):
                grid[y][x] = '.'
            continue
            
        row_idx = y // 16
        for x in range(width):
            if row_idx % 2 == 0:
                if x % 32 == 0 or x % 32 == 31:
                    grid[y][x] = '.'
                    continue
            else:
                if (x + 16) % 32 == 0 or (x + 16) % 32 == 31:
                    grid[y][x] = '.'
                    continue
            
            rel_y = y % 16
            if row_idx % 2 == 0:
                rel_x = x % 32
            else:
                rel_x = (x + 16) % 32
                
            if rel_y == 1 or rel_x == 1:
                grid[y][x] = 'L'
            elif rel_y == 14 or rel_x == 30:
                grid[y][x] = '.'
            elif (x * y + x) % 7 == 0:
                grid[y][x] = 'M'
            else:
                grid[y][x] = 'B'
                
    xpm_lines = []
    xpm_lines.append(f"{width} {height} {len(colors)} 1")
    for key, val in colors.items():
        xpm_lines.append(f"{key} c {val}")
        
    for row in grid:
        xpm_lines.append("".join(row))
        
    return xpm_lines

def write_header_file():
    menu_xpm = generate_menu_background()
    gameplay_xpm = generate_gameplay_background()
    
    out_path = "project/src/game/background_xpms.h"
    with open(out_path, "w") as f:
        f.write("#ifndef _LCOM_BACKGROUND_XPMS_H_\n")
        f.write("#define _LCOM_BACKGROUND_XPMS_H_\n\n")
        
        f.write("static const char *menu_background_xpm[] = {\n")
        for i, line in enumerate(menu_xpm):
            comma = "," if i < len(menu_xpm) - 1 else ""
            f.write(f'    "{line}"{comma}\n')
        f.write("};\n\n")
        
        f.write("static const char *gameplay_background_xpm[] = {\n")
        for i, line in enumerate(gameplay_xpm):
            comma = "," if i < len(gameplay_xpm) - 1 else ""
            f.write(f'    "{line}"{comma}\n')
        f.write("};\n\n")
        
        f.write("#endif // _LCOM_BACKGROUND_XPMS_H_\n")
    print(f"Header file successfully written to {out_path}")

if __name__ == "__main__":
    write_header_file()
