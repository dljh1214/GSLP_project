from get_data import get_d
from mapit import MapGraph
data = get_d()
print(data)
map = MapGraph()
map.build_from_data(data)
map.visualize()
