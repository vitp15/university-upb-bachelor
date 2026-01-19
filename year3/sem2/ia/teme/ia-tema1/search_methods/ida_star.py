from sokoban import Map
from munkres import Munkres

def distance(box, target):
	# Manhattan distance
	return abs(box.x - target[0]) + abs(box.y - target[1])

def euclidean_distance(box, target):
	# Euclidean distance
	return ((box.x - target[0]) ** 2 + (box.y - target[1]) ** 2) ** 0.5

def map_cost(state: Map) -> float:
    # sum of distances from boces to their nearest target
	# + sum of distance between player and nearest box

	if state.is_from_pull:
		return float('inf')

	targets = state.targets.copy()
	boxes = [val for val in state.boxes.values()]
	for box in boxes.copy():
		if (box.x, box.y) in targets:
			targets.remove((box.x, box.y))
			boxes.remove(box)

	if not targets or not boxes:
		return 0

	suma = 0
	for box in boxes:
		minim = float('inf')
		selected_target = None
		if len(targets) > 0:
			for target in targets:
				if distance(box, target) < minim:
					minim = distance(box, target)
					selected_target = target
			targets.remove(selected_target)
			suma += minim
		else:
			break
	
	# 	distances = [[distance(box, target) for target in state.targets] for box in state.boxes.values()]
	# 	mnkrs = Munkres()
	# 	indices = mnkrs.compute(distances)
	# 	suma = 0
	# 	for row, column in indices:
	# 	suma += distances[row][column]

	player_to_box = float('inf')
	for box in state.boxes.values():
		if distance(box, (state.player.x, state.player.y)) < player_to_box:
			player_to_box = distance(box, (state.player.x, state.player.y))
		if player_to_box <= 2 and euclidean_distance(box, (state.player.x, state.player.y)) < 2:
			player_to_box = 1
			break

	return suma + player_to_box

def ida_star(state: Map, h: lambda state: float = map_cost):
	treshold = 0 + h(state)
	iters = 0
	states = 0
	while True:
		iters += 1
		temp, path, states_explored = search(state, 0, treshold, h, {})
		states += states_explored
		if temp == True:
			return temp, path, iters, states
		if temp == float('inf'):
			return False, [], iters, states
		treshold = temp

def search(state: Map, g: float, treshold: float, h: lambda state: float, explored_states: dict[Map, float]):
	explored_states[state] = g
	states_explored = 1
	f: float = g + h(state)
	if f > treshold:
		return f, None, states_explored
	if state.is_solved():
		return True, [state], states_explored
	minimum = float('inf')
	neighbours = state.get_neighbours()
	neighbours.sort(key=lambda x: h(x))
	for neighbour in neighbours:
		if not neighbour in explored_states: \
			# or explored_states[neighbour] > g + 1:  # for minimal path but longer time
			temp = search(neighbour, g + 1, treshold, h, explored_states)
			states_explored += temp[2]
			if temp[0] == True:
				path = temp[1]
				if path is not None:
					path.insert(0, state)
				return True, path, states_explored
			if temp[0] < minimum:
				minimum = temp[0]
	return minimum, None, states_explored
