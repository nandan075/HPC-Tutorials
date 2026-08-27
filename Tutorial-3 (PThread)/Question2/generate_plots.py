import subprocess
import re
import math
import os
import matplotlib.pyplot as plt
import numpy as np

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
PLOTS_DIR = os.path.join(BASE_DIR, "plots")
os.makedirs(PLOTS_DIR, exist_ok=True)

# WSL Path conversion
def to_wsl_path(win_path):
    drive, path = os.path.splitdrive(win_path)
    drive_letter = drive[0].lower()
    linux_path = f"/mnt/{drive_letter}" + path.replace("\\", "/")
    return linux_path

WSL_BASE_DIR = to_wsl_path(BASE_DIR)

# 1. Compile Q2_Parallel.c in WSL
compile_cmd = ["wsl", "bash", "-c", f"cd \"{WSL_BASE_DIR}\" && gcc Q2_Parallel.c -O2 -lpthread -lm -o Parallel"]
print("Compiling Question 2 Parallel.c in WSL...")
res = subprocess.run(compile_cmd, capture_output=True, text=True)
if res.returncode != 0:
    print("Compilation error:", res.stderr)
    exit(1)
print("Compilation successful.")

# Benchmark image dimension (4096 x 4096 = 16.7 Million pixels)
IMAGE_DIM = 4096
threads_list = [1, 2, 4, 8, 16]
avg_times = []
NUM_REPEATS = 3

print(f"\n=======================================================")
print(f" BENCHMARK: Edge Detection ({IMAGE_DIM}x{IMAGE_DIM} image)")
print(f" Threads: {threads_list}")
print("=======================================================")

def run_edge_detection(image_dim, n_threads):
    cmd = ["wsl", "bash", "-c", f"cd \"{WSL_BASE_DIR}\" && ./Parallel {image_dim} {n_threads}"]
    res = subprocess.run(cmd, capture_output=True, text=True)
    out = res.stdout
    
    time_match = re.search(r'Execution time\s*:\s*([\d\.]+)', out)
    if time_match:
        return float(time_match.group(1))
    else:
        raise RuntimeError(f"Failed to parse execution time: {out}\nStderr: {res.stderr}")

for t in threads_list:
    times = []
    for r in range(NUM_REPEATS):
        exec_time = run_edge_detection(IMAGE_DIM, t)
        times.append(exec_time)
    avg_t = float(np.mean(times))
    avg_times.append(avg_t)
    print(f"Threads: {t:>2} | Avg Time: {avg_t:.4f}s (Runs: {[round(x, 4) for x in times]})")

T1 = avg_times[0]
speedups = [T1 / t for t in avg_times]
efficiencies = [s / t for s, t in zip(speedups, threads_list)]

# Save raw results to CSV
csv_path = os.path.join(BASE_DIR, "benchmark_results.csv")
with open(csv_path, "w") as f:
    f.write(f"# Edge Detection Benchmark (Image Size = {IMAGE_DIM}x{IMAGE_DIM})\n")
    f.write("Threads,Time_sec,Speedup,Efficiency\n")
    for t, tm, sp, eff in zip(threads_list, avg_times, speedups, efficiencies):
        f.write(f"{t},{tm:.6f},{sp:.6f},{eff:.6f}\n")
print(f"\nSaved raw benchmark data to: {csv_path}")

# ==========================================
# PLOTTING STYLES & CONFIG
# ==========================================
plt.style.use('seaborn-v0_8-whitegrid' if 'seaborn-v0_8-whitegrid' in plt.style.available else 'default')
plt.rcParams['font.family'] = 'sans-serif'
plt.rcParams['font.size'] = 11

# 1. Threads vs Parallel Execution Time
fig, ax = plt.subplots(figsize=(8, 5), dpi=300)
ax.plot(threads_list, avg_times, marker='o', color='#1f77b4', linewidth=2.2, label='Measured Execution Time')
ax.set_xlabel('Number of Threads ($p$)', fontweight='bold')
ax.set_ylabel('Execution Time (seconds)', fontweight='bold')
ax.set_title(f'Threads vs. Parallel Execution Time ({IMAGE_DIM}x{IMAGE_DIM} Image)', fontsize=13, fontweight='bold', pad=12)
ax.set_xticks(threads_list)
for t, tm in zip(threads_list, avg_times):
    ax.annotate(f'{tm:.3f}s', (t, tm), textcoords="offset points", xytext=(0, 8), ha='center', fontsize=9, fontweight='bold')
ax.legend(frameon=True, facecolor='white', framealpha=0.9)
ax.grid(True, ls="--", alpha=0.5)
plt.tight_layout()
plt.savefig(os.path.join(PLOTS_DIR, "1_threads_vs_execution_time.png"))
plt.close()

# 2. Threads vs Speedup
fig, ax = plt.subplots(figsize=(8, 5), dpi=300)
ax.plot(threads_list, speedups, marker='^', color='#ff7f0e', linewidth=2.2, label='Actual Speedup ($S_p = T_1 / T_p$)')
ax.plot(threads_list, threads_list, linestyle='--', color='#7f7f7f', linewidth=1.8, label='Ideal Linear Speedup ($S = p$)')
ax.set_xlabel('Number of Threads ($p$)', fontweight='bold')
ax.set_ylabel('Speedup ($S_p$)', fontweight='bold')
ax.set_title(f'Threads vs. Speedup ({IMAGE_DIM}x{IMAGE_DIM} Image)', fontsize=13, fontweight='bold', pad=12)
ax.set_xticks(threads_list)
for t, sp in zip(threads_list, speedups):
    ax.annotate(f'{sp:.2f}x', (t, sp), textcoords="offset points", xytext=(0, 8), ha='center', fontsize=9, fontweight='bold')
ax.legend(frameon=True, facecolor='white', framealpha=0.9)
ax.grid(True, ls="--", alpha=0.5)
plt.tight_layout()
plt.savefig(os.path.join(PLOTS_DIR, "2_threads_vs_speedup.png"))
plt.close()

# 3. Threads vs Efficiency
fig, ax = plt.subplots(figsize=(8, 5), dpi=300)
eff_percent = [e * 100 for e in efficiencies]
ax.plot(threads_list, eff_percent, marker='D', color='#2ca02c', linewidth=2.2, label='Actual Efficiency ($E_p = S_p / p$)')
ax.axhline(y=100, linestyle='--', color='#7f7f7f', linewidth=1.8, label='Ideal 100% Efficiency')
ax.set_xlabel('Number of Threads ($p$)', fontweight='bold')
ax.set_ylabel('Parallel Efficiency (%)', fontweight='bold')
ax.set_title(f'Threads vs. Efficiency ({IMAGE_DIM}x{IMAGE_DIM} Image)', fontsize=13, fontweight='bold', pad=12)
ax.set_xticks(threads_list)
ax.set_ylim(0, 115)
for t, eff_val in zip(threads_list, eff_percent):
    ax.annotate(f'{eff_val:.1f}%', (t, eff_val), textcoords="offset points", xytext=(0, 8), ha='center', fontsize=9, fontweight='bold')
ax.legend(frameon=True, facecolor='white', framealpha=0.9)
ax.grid(True, ls="--", alpha=0.5)
plt.tight_layout()
plt.savefig(os.path.join(PLOTS_DIR, "3_threads_vs_efficiency.png"))
plt.close()

# Combined 3-in-1 Dashboard
fig, axes = plt.subplots(1, 3, figsize=(18, 5), dpi=300)

# (1) Time
axes[0].plot(threads_list, avg_times, marker='o', color='#1f77b4', linewidth=2.2)
axes[0].set_xlabel('Number of Threads ($p$)', fontweight='bold')
axes[0].set_ylabel('Execution Time (s)', fontweight='bold')
axes[0].set_title('Threads vs. Execution Time', fontweight='bold')
axes[0].set_xticks(threads_list)
axes[0].grid(True, ls="--", alpha=0.5)

# (2) Speedup
axes[1].plot(threads_list, speedups, marker='^', color='#ff7f0e', linewidth=2.2, label='Actual')
axes[1].plot(threads_list, threads_list, linestyle='--', color='gray', label='Ideal')
axes[1].set_xlabel('Number of Threads ($p$)', fontweight='bold')
axes[1].set_ylabel('Speedup ($S_p$)', fontweight='bold')
axes[1].set_title('Threads vs. Speedup', fontweight='bold')
axes[1].set_xticks(threads_list)
axes[1].legend(frameon=True)
axes[1].grid(True, ls="--", alpha=0.5)

# (3) Efficiency
axes[2].plot(threads_list, eff_percent, marker='D', color='#2ca02c', linewidth=2.2, label='Actual')
axes[2].axhline(y=100, linestyle='--', color='gray', label='Ideal 100%')
axes[2].set_xlabel('Number of Threads ($p$)', fontweight='bold')
axes[2].set_ylabel('Efficiency (%)', fontweight='bold')
axes[2].set_title('Threads vs. Efficiency', fontweight='bold')
axes[2].set_xticks(threads_list)
axes[2].set_ylim(0, 115)
axes[2].legend(frameon=True)
axes[2].grid(True, ls="--", alpha=0.5)

fig.suptitle(f'Parallel Edge Detection ({IMAGE_DIM}x{IMAGE_DIM} Image) - Pthreads Performance Analysis', fontsize=15, fontweight='bold', y=1.02)
plt.tight_layout()
plt.savefig(os.path.join(PLOTS_DIR, "all_3_plots_combined.png"), bbox_inches='tight')
plt.close()

print("\n--- All plots successfully generated in:", PLOTS_DIR)
