import sys
from sokoban import (
	Box,
	DOWN,
	Map,
	Player
)
from search_methods.simmulated_annealing import simulated_annealing
from search_methods.ida_star import ida_star
from sokoban.gif import save_images, create_gif
import random
import numpy as np

if __name__ == '__main__':
	if len(sys.argv) != 3:
		print("Usage: python main.py <ida* or simmulated-annealing> <map_name>")
		sys.exit(1)
	random.seed(0)
	np.random.seed(0)
	alghorithm = sys.argv[1]
	if alghorithm not in ["ida*", "simmulated-annealing"]:
		print("Usage: python main.py <ida* or simmulated-annealing> <map_name>")
		sys.exit(1)
	folder = "images_simmulated_anneling" if alghorithm == "simmulated-annealing" else "images_ida_star"
	alghoritm = ida_star if alghorithm == "ida*" else simulated_annealing
	full_map_name = sys.argv[2]
	map_name = full_map_name.split(".")[0]
	map_from_yaml = Map.from_yaml(f'tests/{full_map_name}')
	# map_from_yaml.plot_map()
	print(map_from_yaml, end="\n\n")
	res = alghoritm(map_from_yaml)
	print(res[0], "\nPath len:", len(res[1]), "\niterations:", res[2], "\nStates explored:", res[3], "\nPull moves:", len([1 for move in res[1] if move.is_from_pull]))
	print(res[1][-1])
	# save_images(res[1], f'{folder}/{map_name}')
	# create_gif(f'{folder}/{map_name}', f'{map_name}.gif', folder)
