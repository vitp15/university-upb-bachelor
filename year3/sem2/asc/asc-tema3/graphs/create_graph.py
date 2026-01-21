import re
import matplotlib.pyplot as plt

# Filenames for each implementation
files = {
    'neopt': 'neopt.txt',
    'blas': 'blas.txt',
    'opt_m': 'opt_m.txt'
}

# Dictionary to hold data
data = {}

# Parse each file
for label, filename in files.items():
    Ns = []
    times = []
    with open(filename, 'r') as f:
        for line in f:
            match = re.search(r'N=(\d+): Time=([\d.]+)', line)
            if match:
                Ns.append(int(match.group(1)))
                times.append(float(match.group(2)))
    data[label] = (Ns, times)

# Plotting
plt.figure(figsize=(8, 6))
for label, (Ns, times) in data.items():
    plt.plot(Ns, times, marker='o', label=label)

plt.xlabel('N')
plt.ylabel('Time (s)')
plt.title('Execution Time vs. N for Implementations')
plt.legend()
plt.grid(True)
plt.tight_layout()

# Save to file before showing
plt.savefig('comparison.png', dpi=300)
print("Grafic salvat în comparison.png")

# Show on screen
plt.show()
