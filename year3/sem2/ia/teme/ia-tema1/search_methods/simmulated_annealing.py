import random, numpy as np, sys
from sokoban import Map
from sokoban.map import OBSTACLE_SYMBOL, BOX_SYMBOL
from collections import deque
from munkres import Munkres

def compute_costs_from_targets(game_map, target) -> dict[tuple[int, int], float]:
	costs: dict[tuple[int, int], float] = {}
	queue = deque()

	costs[target] = 0.0
	queue.append(target)

	# Standard BFS loop
	while queue:
		current_pos = queue.popleft()
		current_cost = costs[current_pos]
		x, y = current_pos

		# Define valid move directions: up, down, left, right.
		for dx, dy in [(-1, 0), (1, 0), (0, -1), (0, 1)]:
			nx, ny = x + dx, y + dy
			
			# Check if the new position is within bounds of the map.
			if 0 <= nx < game_map.length and 0 <= ny < game_map.width:
				# Skip the position if it contains an obstacle.
				if game_map.map[nx][ny] == OBSTACLE_SYMBOL:
					continue
				# If this cell has not been visited, set its cost and add it to the queue.
				if (nx, ny) not in costs:
					costs[(nx, ny)] = current_cost + 1
					queue.append((nx, ny))
	return costs

def compute_all_costs(game_map) -> dict[tuple[int, int], dict[tuple[int, int], float]]:
	all_costs = {}
	for target in game_map.targets:
		all_costs[target] = compute_costs_from_targets(game_map, target)
	return all_costs

def compute_dead_zones(game_map) -> set[tuple[int, int]]:
	dead_zones_start = set()
	for i in range(game_map.length):
		for j in range(game_map.width):
			if game_map.map[i][j] == OBSTACLE_SYMBOL:
				continue
			# check if from this position you can exit only by pulling
			all_pos = [(dx, dy) for dx, dy in [(-1, 0), (1, 0), (0, -1), (0, 1)]
					if 0 <= i + dx < game_map.length and 0 <= j + dy < game_map.width and game_map.map[i + dx][j + dy] != OBSTACLE_SYMBOL]
			if len(all_pos) <= 2:
				if len(all_pos) == 2 and (all_pos[0][0] == all_pos[1][0] or \
					all_pos[0][1] == all_pos[1][1]):
					continue
				dead_zones_start.add((i, j))

	dead_zones = []
	for start in dead_zones_start:
		i, j = start
		all_dirs = [(dx, dy) for dx, dy in [(-1, 0), (1, 0), (0, -1), (0, 1)]
		   			if 0 <= i + dx < game_map.length and 0 <= j + dy < game_map.width and game_map.map[i + dx][j + dy] != OBSTACLE_SYMBOL]
		for dx, dy in all_dirs:
			vertical = dy == 0
			queue = deque()
			if i + dx >= 0 and i + dx < game_map.length \
				and j + dy >= 0 and j + dy < game_map.width \
				and game_map.map[i + dx][j + dy] != OBSTACLE_SYMBOL:
				queue.append((i + dx, j + dy))
			curr_dead_zone = set([start])
			can_exit = False
			while queue:
				current_pos = queue.popleft()
				x, y = current_pos
				if game_map.map[x][y] == OBSTACLE_SYMBOL:
					continue
				if vertical:
					if y - 1 >= 0 and y + 1 < game_map.width \
						and game_map.map[x][y - 1] != OBSTACLE_SYMBOL and game_map.map[x][y + 1] != OBSTACLE_SYMBOL:
						can_exit = True
						continue
				else:
					if x - 1 >= 0 and x + 1 < game_map.length \
						and game_map.map[x - 1][y] != OBSTACLE_SYMBOL and game_map.map[x + 1][y] != OBSTACLE_SYMBOL:
						can_exit = True
						continue
				if x + dx >= 0 and x + dx < game_map.length \
					and y + dy >= 0 and y + dy < game_map.width \
					and game_map.map[x + dx][y + dy] != OBSTACLE_SYMBOL:
					queue.append((x + dx, y + dy))
				curr_dead_zone.add(current_pos)
			if curr_dead_zone not in dead_zones and not can_exit:
				dead_zones.append((curr_dead_zone, len([target for target in game_map.targets if target in curr_dead_zone])))
			elif set([start]) not in dead_zones and can_exit and sum([1 for s in dead_zones if start in s]) == 0:
				dead_zones.append((set([start]), 1 if start in game_map.targets else 0))
	for target in game_map.targets:
		if target in dead_zones_start:
			dead_zones_start.remove(target)
	return dead_zones, dead_zones_start

costs: dict[tuple[int, int], dict[tuple[int, int], float]] = None
dead_zones: list[tuple[set[tuple[int, int]], int]] = None # (dead zone (as set of positions in this dead_zone), number of targets in dead zone)
dead_zones_start: set[tuple[int, int]] = None # positions in dead zone that are targets

def softmax(x: np.array) -> float:
	e_x = np.exp(x - np.max(x))
	return e_x / e_x.sum()

def distance(box, target):
	# Manhattan distance
	return abs(box.x - target[0]) + abs(box.y - target[1])

def euclidean_distance(box, target):
	# Euclidean distance
	return ((box.x - target[0]) ** 2 + (box.y - target[1]) ** 2) ** 0.5

def map_cost(state: Map) -> float:
	if state.is_from_pull:
		# return sys.float_info.max
		pass
	global costs, dead_zones, dead_zones_start
	if costs is None:
		costs = compute_all_costs(state)
	if dead_zones is None or dead_zones_start:
		dead_zones, dead_zones_start = compute_dead_zones(state)

	# check if in dead zone
	for dead_zone, num_targets in dead_zones:
		if sum([1 for box in state.boxes.values() if (box.x, box.y) in dead_zone]) > num_targets:
			return sys.float_info.max
	for box in state.boxes.values():
		if (box.x, box.y) in dead_zones_start:
			return sys.float_info.max

	distances = [[costs[target][(box.x, box.y)] for target in state.targets] for box in state.boxes.values()]
	mnkrs = Munkres()
	indices = mnkrs.compute(distances)
	suma = 0
	for row, column in indices:
		suma += distances[row][column]

	player_to_box = sys.float_info.max
	for box in state.boxes.values():
		if distance(box, (state.player.x, state.player.y)) < player_to_box:
			player_to_box = distance(box, (state.player.x, state.player.y))
	if player_to_box < 2:
		player_to_box = 1
	return suma + player_to_box

def simulated_annealing(
	initial: Map, 
	t_init: float = 700., 
	t_final: float = 1.,
	cooling: float = 0.95,
	alpha: float = 0.02,
	max_iters: int = 100000
):
	state = initial.copy()
	t = t_init
	iters, states, from_pulls = 0, 0, 0
	path = []
	old_state = None
	explored_states = set()
	
	while iters < max_iters:
		if old_state != state:
			if state.is_from_pull:
				from_pulls += 1
			path.append(state)
			explored_states.add(state)
		old_state = state

		if iters % 150 == 0:
			explored_states.clear()

		iters += 1
		if state.is_solved():
			break
		
		if iters < 1000:
			neighbors = [neigh for neigh in state.get_neighbours() if neigh not in explored_states and map_cost(neigh) != sys.float_info.max
								and not neigh.is_from_pull]
			if len(neighbors) == 0:
				neighbors = [neigh for neigh in state.get_neighbours() if map_cost(neigh) != sys.float_info.max and not neigh.is_from_pull]
			if len(neighbors) == 0:
				neighbors = state.get_neighbours()
				explored_states.clear()
		elif iters < 10000:
			neighbors = [neigh for neigh in state.get_neighbours() if neigh not in explored_states and map_cost(neigh) != sys.float_info.max
								and not neigh.is_from_pull]
			if len(neighbors) == 0:
				neighbors = [neigh for neigh in state.get_neighbours() if neigh not in explored_states]
			if len(neighbors) == 0:
				neighbors = state.get_neighbours()
				explored_states.clear()
		else:
			neighbors = [neigh for neigh in state.get_neighbours() if neigh not in explored_states]
			if len(neighbors) == 0:
				neighbors = state.get_neighbours()
				explored_states.clear()
		scores = [map_cost(neighbour_state) for neighbour_state in neighbors]
		index = np.random.choice(len(neighbors), p=softmax(-np.array(scores)))
		states += len(neighbors)
		
		neigh = neighbors[index]
		if map_cost(neigh) < map_cost(state):
			state = neigh
		else:
			delta = -abs(map_cost(neigh) - map_cost(state))
			probability = np.exp(delta / (t * alpha))
			choice = random.random()
			if choice <= probability and map_cost(neigh) != sys.float_info.max:
				state = neigh
		t = t * cooling
		if t < t_final:
			# break
			t = t_init
			explored_states.clear()

	return state.is_solved(), path, iters, states, from_pulls
