import matplotlib.pyplot as plt

# Read data from file
sizes = []
times = []

with open("knapSack_1.txt", "r") as f:
    for line in f:
        n, t = line.split()
        sizes.append(int(n))
        times.append(float(t))

# Plot graph
plt.plot(sizes, times, marker='o', linestyle='-', linewidth=2)
plt.xlabel("Size")
plt.ylabel("Execution Time (seconds)")
plt.title("Fractional Knapsack Problem")
plt.grid(True)
plt.show()
