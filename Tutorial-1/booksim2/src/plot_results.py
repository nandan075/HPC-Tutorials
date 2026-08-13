import matplotlib.pyplot as plt

# Injection Rates (Step = 0.006)
rates = [0.006, 0.012, 0.018, 0.024, 0.030, 0.036, 0.042, 0.048, 0.054, 0.060]

# Measured Latencies from BookSim 2.0 Simulation Runs
mesh_latency  = [72.8325, 335.8390, 295.8400, 352.9740, 376.8560, 228.8140, 241.9260, 246.2850, 264.6560, 286.9670]
torus_latency = [58.8789, 115.4700, 527.5320, 379.2640, 427.4390, 469.2760, 485.7100, 279.8640, 288.8480, 318.0810]

# Print Summary Table
print("==========================================================================")
print("             BookSim 2.0 Benchmark: Mesh & Torus Separate Plots          ")
print("==========================================================================")
print(f"{'Step':<5} | {'Injection Rate':<15} | {'Mesh Latency':<16} | {'Torus Latency':<16}")
print("-" * 65)

for i in range(len(rates)):
    print(f"{i+1:<5} | {rates[i]:<15.3f} | {mesh_latency[i]:<16.4f} | {torus_latency[i]:<16.4f}")

print("==========================================================================")

# ---------------------------------------------------------
# IMAGE 1: 8x8 Mesh Latency Plot
# ---------------------------------------------------------
plt.figure(figsize=(9, 6), dpi=300)
plt.plot(rates, mesh_latency, 'o-r', label='8x8 Mesh (k=8, n=2)', linewidth=2.5, markersize=8)
plt.title('BookSim 2.0: 8x8 Mesh Packet Latency vs. Injection Rate', fontsize=13, fontweight='bold', pad=15)
plt.xlabel('Injection Rate (packets/node/cycle)', fontsize=11)
plt.ylabel('Average Packet Latency (cycles)', fontsize=11)
plt.grid(True, linestyle='--', alpha=0.6)
plt.legend(fontsize=11)
plt.tight_layout()

mesh_img = 'mesh_latency_plot.png'
plt.savefig(mesh_img, dpi=300)
plt.close()
print(f"[+] Image 1 saved: '{mesh_img}'")

# ---------------------------------------------------------
# IMAGE 2: 8x8 Torus Latency Plot
# ---------------------------------------------------------
plt.figure(figsize=(9, 6), dpi=300)
plt.plot(rates, torus_latency, 's-b', label='8x8 Torus (k=8, n=2)', linewidth=2.5, markersize=8)
plt.title('BookSim 2.0: 8x8 Torus Packet Latency vs. Injection Rate', fontsize=13, fontweight='bold', pad=15)
plt.xlabel('Injection Rate (packets/node/cycle)', fontsize=11)
plt.ylabel('Average Packet Latency (cycles)', fontsize=11)
plt.grid(True, linestyle='--', alpha=0.6)
plt.legend(fontsize=11)
plt.tight_layout()

torus_img = 'torus_latency_plot.png'
plt.savefig(torus_img, dpi=300)
plt.close()
print(f"[+] Image 2 saved: '{torus_img}'")

print("\nDone! Both separate plots have been created.")
