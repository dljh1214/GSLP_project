import networkx as nx
import matplotlib.pyplot as plt



class MapGraph:
    class Node:
        def __init__(self, node_id):
            self.id = node_id
            self.edges = {}
    def __init__(self):
        self.nodes = {}
        self.positions = {}
        self.node_count = 0
        self.path = []

    def add_node(self, pos):
        node = self.Node(self.node_count)
        self.nodes[self.node_count] = node
        self.positions[self.node_count] = pos
        self.path.append(self.node_count)
        self.node_count += 1
        return node.id

    def add_edge(self, from_id, to_id, weight, direction):
        self.nodes[from_id].edges[to_id] = (weight, direction)
        self.nodes[to_id].edges[from_id] = (weight, direction)  # 양방향

    def rotate_left(self, v):
        x, y = v
        return -y, x

    def rotate_right(self, v):
        x, y = v
        return y, -x

    def rotate_180(self, v):
        x, y = v
        return -x, -y

    def build_from_data(self, data):
        current_pos = (0, 0)
        current_dir = (0, 1)
        current_node = self.add_node(current_pos)
        forward_count = 0

        for direction in data:
            if direction == 8:
                forward_count += 1
            else:
                if forward_count > 0:
                    dx, dy = current_dir
                    new_pos = (current_pos[0] + dx * forward_count,
                               current_pos[1] + dy * forward_count)
                    next_node = self.add_node(new_pos)
                    self.add_edge(current_node, next_node, forward_count, 8)
                    current_node = next_node
                    current_pos = new_pos
                    forward_count = 1
                if direction == 4:
                    current_dir = self.rotate_left(current_dir)
                elif direction == 6:
                    current_dir = self.rotate_right(current_dir)
                elif direction == 2:
                    current_dir = self.rotate_180(current_dir)

        if forward_count > 0:
            dx, dy = current_dir
            new_pos = (current_pos[0] + dx * forward_count,
                       current_pos[1] + dy * forward_count)
            next_node = self.add_node(new_pos)
            self.add_edge(current_node, next_node, forward_count, 8)

    def visualize(self, scale=100):
        G = nx.Graph()
        for node_id in self.nodes:
            G.add_node(node_id)

        for from_id, node in self.nodes.items():
            for to_id, (weight, direction) in node.edges.items():
                if not G.has_edge(from_id, to_id):
                    G.add_edge(from_id, to_id, weight=weight, direction=direction)
        scaled_pos = {
            node_id: (x * scale, y * scale)
            for node_id, (x, y) in self.positions.items()
        }
        nx.draw(G, scaled_pos, with_labels=True, node_color='lightblue',
                node_size=800, font_weight='bold')
        edge_labels = {}
        for u, v, data in G.edges(data=True):
            label = f"{data['weight']}"
            edge_labels[(u, v)] = label

        nx.draw_networkx_edge_labels(G, scaled_pos, edge_labels=edge_labels)
        plt.title("Map Graph (Weight = Distance)")
        plt.axis("off")
        plt.gca().set_aspect('equal')
        plt.show()