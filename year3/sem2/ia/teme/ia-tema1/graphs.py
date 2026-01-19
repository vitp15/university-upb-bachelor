import os
import re
import matplotlib.pyplot as plt
import pandas as pd

def parse_results_file(path):
	"""
	Parse a results text file and extract:
	- real time in seconds
	- states explored
	- pull moves
	"""
	metrics = {'time': None, 'states': None, 'pulls': None}
	with open(path) as f:
		text = f.read()
	# real time: "real XmY.ZZs"
	m = re.search(r'real\s+(\d+)m([\d\.]+)s', text)
	if m:
		minutes = float(m.group(1))
		seconds = float(m.group(2))
		metrics['time'] = minutes * 60 + seconds
	# states explored: "States explored: N"
	m = re.search(r'States explored:\s*(\d+)', text)
	if m:
		metrics['states'] = int(m.group(1))
	# pull moves: "Pull moves:\s*(\d+)"
	m = re.search(r'Pull moves:\s*(\d+)', text)
	if m:
		metrics['pulls'] = int(m.group(1))
	return metrics

# base folder containing the algorithm subfolders
base_folder = 'results'

# algorithms directories
algorithms = [d for d in os.listdir(base_folder) if os.path.isdir(os.path.join(base_folder, d))]

# collect data
data = []
for algo in algorithms:
	algo_folder = os.path.join(base_folder, algo)
	for fname in os.listdir(algo_folder):
		if fname.endswith('.txt'):
			map_name = os.path.splitext(fname)[0]  # e.g. 'easy_map1'
			metrics = parse_results_file(os.path.join(algo_folder, fname))
			data.append({'algorithm': algo, 'map': map_name, **metrics})

# build a DataFrame
df = pd.DataFrame(data)

# ensure maps are sorted consistently
df['map'] = pd.Categorical(df['map'], sorted(df['map'].unique()))
df = df.sort_values(['map', 'algorithm'])

# plot each metric separately
for metric, ylabel in [('time', 'Execution Time (s)'), ('states', 'States Explored'), ('pulls', 'Pull Moves')]:
	plt.figure()
	ax = plt.gca()
	for algo in df['algorithm'].unique():
		subset = df[df['algorithm'] == algo]
		ax.plot(subset['map'], subset[metric], label=algo)
	ax.set_title(f'Comparison of {ylabel} by Map')
	ax.set_xlabel('Map')
	ax.set_ylabel(ylabel)
	ax.legend()
	plt.xticks(rotation=45)
	plt.tight_layout()
	plt.show()
