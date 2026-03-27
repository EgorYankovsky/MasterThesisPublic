import matplotlib.pyplot as plt
import sys
import os

#points_debug_path = "..\\Data\\Output\\Meshes\\Default\\points.txt"
#edges_debug_path = "..\\Data\\Output\\Meshes\\Default\\edges.txt"
#borders_debug_path = "..\\Data\\Output\\Meshes\\Default\\borders.txt"
points_debug_path = "..\\Data\\Output\\TestMeshA\\points.txt"
edges_debug_path = "..\\Data\\Output\\TestMeshA\\edges.txt"
borders_debug_path = "..\\Data\\Output\\TestMeshA\\borders.txt"

class Point():
    def __init__(self, x : float, y : float, z:float):
        self.x = x
        self.y = y
        self.z = z

class Rib():
    def __init__(self, r1 : int, r2 : int):
        self.r1 = r1
        self.r2 = r2

points_arr = []
edges_arr = []
borders_arr = set()

_bmax = -1.0 * float(sys.float_info.max)
_bmin = float(sys.float_info.max)

def read_points(source_path : str):
    global _bmax, _bmin
    f = open(source_path, 'r')
    lines = f.readlines()
    lines.pop(0)
    for line in lines:
        data = line.split(" ") 
        try:
            while True:
                data.remove('')
        except:
            pass
        points_arr.append(Point(float(data[0]), float(data[1]), float(data[2])))
        if float(data[0]) > _bmax: _bmax = float(data[0])
        if float(data[0]) < _bmin: _bmin = float(data[0])
        
        if float(data[1]) > _bmax: _bmax = float(data[1])
        if float(data[1]) < _bmin: _bmin = float(data[1])
        
        if float(data[2]) > _bmax: _bmax = float(data[2])
        if float(data[2]) < _bmin: _bmin = float(data[2])
        
        
def read_edges(source_path : str):
    f = open(source_path, 'r')
    lines = f.readlines()
    lines.pop(0)
    for line in lines:
        data = line.split(" ")
        edges_arr.append(Rib(int(data[0]), int(data[1])))
    
def read_border_ribs(source_path : str):
    f = open(source_path, 'r')
    lines = f.readlines()
    lines.pop(0)
    for line in lines:
        data = line.split(" ")
        data.pop(0)
        data.pop(0)
        #data.pop(0)
        for item in data:
            if item.isdigit():
                borders_arr.add(int(item))
        

def draw_scatter(output_status : int):
    global _bmax, _bmin
    fig = plt.figure(figsize=(19.20, 10.80))
    ax = fig.add_subplot(projection="3d")
    ax.set_xlabel('X Label')
    ax.set_ylabel('Y Label')
    ax.set_zlabel('Z Label')

    center_x, center_y, center_z = 0.0, 0.0, 0.0
    for point in points_arr:
        center_x += point.x
        center_y += point.y
        center_z += point.z
    center_x /= len(points_arr)
    center_y /= len(points_arr)
    center_z /= len(points_arr)
    ax.set_xlim(center_x - 1.25 * _bmax, center_x + 1.25 * _bmax)
    ax.set_ylim(center_y - 1.25 * _bmax, center_y + 1.25 * _bmax)
    ax.set_zlim(center_z - 1.25 * _bmax, center_z + 1.25 * _bmax)
    
    ax.xaxis.set_pane_color((1.0, 1.0, 1.0, 1.0))
    ax.yaxis.set_pane_color((1.0, 1.0, 1.0, 1.0))
    ax.zaxis.set_pane_color((1.0, 1.0, 1.0, 1.0))
    ax.grid(False)
    #plt.axis('off')
    for point in points_arr:
        ax.scatter(point.x, point.y, point.z, color="black")
    rib_num = 0
    for rib in edges_arr:
        line_width = 0
        line_color = ''
        if rib_num in borders_arr: 
            line_width = 2
            line_color = 'black'
        else: 
            line_width = 1
            line_color = 'grey'
        x = [points_arr[rib.r1].x, points_arr[rib.r2].x]
        y = [points_arr[rib.r1].y, points_arr[rib.r2].y] 
        z = [points_arr[rib.r1].z, points_arr[rib.r2].z]
        xm = (x[0] + x[1]) * 0.5
        ym = (y[0] + y[1]) * 0.5
        zm = (z[0] + z[1]) * 0.5
        #ax.text(xm, ym, zm, rib_num, fontsize=7, color='blue')
        ax.plot(x, y, z, color=line_color, lw=line_width)
        rib_num += 1
    if output_status == 0:
        plt.show()
    elif output_status == 1:
        plt.savefig("pythonScripts\\Pictures\\mesh.png")
    else:
        print("Unexpected output status")
        sys.exit(-1)


if __name__ == "__main__":
    args = sys.argv
    
    #points_path = os.path.abspath(args[1])
    #ribs_path = os.path.abspath(args[2])
    #border_ribs_path = os.path.abspath(args[3])
    #output_status = int(args[4])

    points_path = os.path.abspath(points_debug_path)
    edges_path = os.path.abspath(edges_debug_path)
    borders_path = os.path.abspath(borders_debug_path)
    output_status = int(0)


    read_points(points_path)
    read_edges(edges_path)
    read_border_ribs(borders_path)
    picture_output = output_status
    draw_scatter(picture_output)
