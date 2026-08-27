import subprocess
import re
import math
import os
import matplotlib.pyplot as plt
import numpy as np

# Directory paths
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

# 1. Compile Q1_Parallel.c in WSL
compile_cmd = ["wsl", "bash", "-c", f"cd \"{WSL_BASE_DIR}\" && gcc Q1_Parallel.c -O2 -lpthread -lm -o Parallel"]
print("Compiling Parallel.c in WSL...")
res = subprocess.run(compile_cmd, capture_output=True, text=True)
if res.returncode != 0:
    print("Compilation error:", res.stderr)
    exit(1)
print("Compilation successful.")

def run_monte_carlo(n_points, n_threads):
    cmd = ["wsl", "bash", "-c", f"cd \"{WSL_BASE_DIR}\" && ./Parallel {n_points} {n_threads}"]
    res = subprocess.run(cmd, capture_output=True, text=True)
    out = res.stdout
    
    pi_match = re.search(r'Estimated Pi\s*:\s*([\d\.]+)', out)
    err_match = re.search(r'Error\s*:\s*([\d\.eE+-]+)', out)
    time_match = re.search(r'Execution time\s*:\s*([\d\.]+)', out)
    
    if pi_match and err_match and time_match:
        return float(pi_match.group(1)), float(err_match.group(1)), float(time_match.group(1))
    else:
        raise RuntimeError(f"Failed to parse output: {out}\nStderr: {res.stderr}")

# ==========================================
# EXPERIMENT 1: Varying Points (PDF specifications: 10, 10^2, 10^4, 10^6, 10^7, 10^8, 10^9)
# ==========================================
print("\n=======================================================")
print(" EXPERIMENT 1: Points [10, 10^2, 10^4, 10^6, 10^7, 10^8, 10^9]")
print("=======================================================")
points_list = [10, 100, 10000, 1000000, 10000000, 100000000, 1000000000]
est_pi_list = []
error_list = []

for n in points_list:
    pi_est, err, t_taken = run_monte_carlo(n, 8)
    est_pi_list.append(pi_est)
    error_list.append(err)
    p_label = f"10^{int(math.log10(n))}" if math.log10(n).is_integer() else str(n)
    print(f"Points: {p_label:<6} ({n:>10}) | Est Pi: {pi_est:.8f} | Error: {err:.8f} | Time: {t_taken:.4f}s")

# ==========================================
# EXPERIMENT 2: Varying Threads (PDF: 1, 2, 4, 8, 16 with N = 10^9)
# ==========================================
N_FIXED = 1000000000  # 10^9 points
threads_list = [1, 2, 4, 8, 16]
avg_times = []
NUM_REPEATS = 2

print("\n=======================================================")
print(f" EXPERIMENT 2: Threads [1, 2, 4, 8, 16] (N = 10^9 Points)")
print("=======================================================")
for t in threads_list:
    times = []
    for r in range(NUM_REPEATS):
        _, _, exec_time = run_monte_carlo(N_FIXED, t)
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
    f.write("# Part 1: Points vs Pi and Error (Threads=8)\n")
    f.write("Points,Estimated_Pi,Error\n")
    for p, pi_val, err_val in zip(points_list, est_pi_list, error_list):
        f.write(f"{p},{pi_val},{err_val}\n")
    f.write("\n# Part 2: Threads vs Time, Speedup, Efficiency (N=10^9)\n")
    f.write("Threads,Time_sec,Speedup,Efficiency\n")
    for t, tm, sp, eff in zip(threads_list, avg_times, speedups, efficiencies):
        f.write(f"{t},{tm:.6f},{sp:.6f},{eff:.6f}\n")
print(f"\nSaved raw data to {csv_path}")

# ==========================================
# PLOTTING STYLES & CONFIG
# ==========================================
plt.style.use('seaborn-v0_8-whitegrid' if 'seaborn-v0_8-whitegrid' in plt.style.available else 'default')
plt.rcParams['font.family'] = 'sans-serif'
plt.rcParams['font.size'] = 11

# 1. Points vs Estimated Pi
fig, ax = plt.subplots(figsize=(8, 5), dpi=300)
ax.plot(points_list, est_pi_list, marker='o', color='#1f77b4', linewidth=2, label='Estimated $\\pi$')
ax.axhline(y=math.pi, color='#d62728', linestyle='--', linewidth=1.5, label=f'True $\\pi$ ({math.pi:.6f})')
ax.set_xscale('log')
ax.set_xlabel('Number of Points ($N$)', fontweight='bold')
ax.set_ylabel('Estimated Value of $\\pi$', fontweight='bold')
ax.set_title('Number of Points vs. Estimated $\\pi$', fontsize=13, fontweight='bold', pad=12)
ax.legend(frameon=True, facecolor='white', framealpha=0.9)
ax.grid(True, which="both", ls="--", alpha=0.5)
plt.tight_layout()
plt.savefig(os.path.join(PLOTS_DIR, "1_points_vs_estimated_pi.png"))
plt.close()

# 2. Points vs Error
fig, ax = plt.subplots(figsize=(8, 5), dpi=300)
ax.plot(points_list, error_list, marker='s', color='#e377c2', linewidth=2, label='Measured Absolute Error $|\\pi_{est} - \\pi|$')
ref_x = np.array(points_list)
ref_y = 1.0 / np.sqrt(ref_x)
ref_y = ref_y * (error_list[len(error_list)//2] / (1.0 / np.sqrt(points_list[len(points_list)//2])))
ax.plot(ref_x, ref_y, linestyle=':', color='gray', linewidth=1.5, label='Theoretical Trend $\\mathcal{O}(1/\\sqrt{N})$')
ax.set_xscale('log')
ax.set_yscale('log')
ax.set_xlabel('Number of Points ($N$)', fontweight='bold')
ax.set_ylabel('Absolute Error ($|\\pi_{est} - \\pi|$)', fontweight='bold')
ax.set_title('Number of Points vs. Error (Log-Log Scale)', fontsize=13, fontweight='bold', pad=12)
ax.legend(frameon=True, facecolor='white', framealpha=0.9)
ax.grid(True, which="both", ls="--", alpha=0.5)
plt.tight_layout()
plt.savefig(os.path.join(PLOTS_DIR, "2_points_vs_error.png"))
plt.close()

# 3. Threads vs Execution Time
fig, ax = plt.subplots(figsize=(8, 5), dpi=300)
ax.plot(threads_list, avg_times, marker='o', color='#2ca02c', linewidth=2.2, label='Execution Time')
ax.set_xlabel('Number of Threads ($p$)', fontweight='bold')
ax.set_ylabel('Execution Time (seconds)', fontweight='bold')
ax.set_title('Number of Threads vs. Execution Time ($N = 10^9$ Points)', fontsize=13, fontweight='bold', pad=12)
ax.set_xticks(threads_list)
for t, tm in zip(threads_list, avg_times):
    ax.annotate(f'{tm:.2f}s', (t, tm), textcoords="offset points", xytext=(0, 8), ha='center', fontsize=9, fontweight='bold')
ax.legend(frameon=True, facecolor='white', framealpha=0.9)
ax.grid(True, ls="--", alpha=0.5)
plt.tight_layout()
plt.savefig(os.path.join(PLOTS_DIR, "3_threads_vs_execution_time.png"))
plt.close()

# 4. Threads vs Speedup
fig, ax = plt.subplots(figsize=(8, 5), dpi=300)
ax.plot(threads_list, speedups, marker='^', color='#ff7f0e', linewidth=2.2, label='Actual Speedup ($S_p = T_1 / T_p$)')
ax.plot(threads_list, threads_list, linestyle='--', color='#7f7f7f', linewidth=1.8, label='Ideal Linear Speedup ($S = p$)')
ax.set_xlabel('Number of Threads ($p$)', fontweight='bold')
ax.set_ylabel('Speedup ($S_p$)', fontweight='bold')
ax.set_title('Number of Threads vs. Speedup ($N = 10^9$ Points)', fontsize=13, fontweight='bold', pad=12)
ax.set_xticks(threads_list)
for t, sp in zip(threads_list, speedups):
    ax.annotate(f'{sp:.2f}x', (t, sp), textcoords="offset points", xytext=(0, 8), ha='center', fontsize=9, fontweight='bold')
ax.legend(frameon=True, facecolor='white', framealpha=0.9)
ax.grid(True, ls="--", alpha=0.5)
plt.tight_layout()
plt.savefig(os.path.join(PLOTS_DIR, "4_threads_vs_speedup.png"))
plt.close()

# 5. Threads vs Efficiency
fig, ax = plt.subplots(figsize=(8, 5), dpi=300)
eff_percent = [e * 100 for e in efficiencies]
ax.plot(threads_list, eff_percent, marker='D', color='#9467bd', linewidth=2.2, label='Actual Efficiency ($E_p = S_p / p$)')
ax.axhline(y=100, linestyle='--', color='#7f7f7f', linewidth=1.8, label='Ideal 100% Efficiency')
ax.set_xlabel('Number of Threads ($p$)', fontweight='bold')
ax.set_ylabel('Parallel Efficiency (%)', fontweight='bold')
ax.set_title('Number of Threads vs. Efficiency ($N = 10^9$ Points)', fontsize=13, fontweight='bold', pad=12)
ax.set_xticks(threads_list)
ax.set_ylim(0, 115)
for t, eff_val in zip(threads_list, eff_percent):
    ax.annotate(f'{eff_val:.1f}%', (t, eff_val), textcoords="offset points", xytext=(0, 8), ha='center', fontsize=9, fontweight='bold')
ax.legend(frameon=True, facecolor='white', framealpha=0.9)
ax.grid(True, ls="--", alpha=0.5)
plt.tight_layout()
plt.savefig(os.path.join(PLOTS_DIR, "5_threads_vs_efficiency.png"))
plt.close()

# Combined Dashboard
fig = plt.figure(figsize=(16, 10), dpi=300)
gs = fig.add_gridspec(2, 6, hspace=0.35, wspace=0.35)

ax1 = fig.add_subplot(gs[0, :3])
ax1.plot(points_list, est_pi_list, marker='o', color='#1f77b4', linewidth=2, label='Estimated $\\pi$')
ax1.axhline(y=math.pi, color='#d62728', linestyle='--', linewidth=1.5, label='True $\\pi$')
ax1.set_xscale('log')
ax1.set_xlabel('Number of Points ($N$)', fontweight='bold')
ax1.set_ylabel('Estimated $\\pi$', fontweight='bold')
ax1.set_title('(1) Number of Points vs. Estimated $\\pi$', fontweight='bold')
ax1.legend(frameon=True)
ax1.grid(True, which="both", ls="--", alpha=0.5)

ax2 = fig.add_subplot(gs[0, 3:])
ax2.plot(points_list, error_list, marker='s', color='#e377c2', linewidth=2, label='Measured Error')
ax2.plot(ref_x, ref_y, linestyle=':', color='gray', label='Theory $\\mathcal{O}(1/\\sqrt{N})$')
ax2.set_xscale('log')
ax2.set_yscale('log')
ax2.set_xlabel('Number of Points ($N$)', fontweight='bold')
ax2.set_ylabel('Absolute Error', fontweight='bold')
ax2.set_title('(2) Number of Points vs. Error (Log-Log Scale)', fontweight='bold')
ax2.legend(frameon=True)
ax2.grid(True, which="both", ls="--", alpha=0.5)

ax3 = fig.add_subplot(gs[1, :2])
ax3.plot(threads_list, avg_times, marker='o', color='#2ca02c', linewidth=2)
ax3.set_xlabel('Threads ($p$)', fontweight='bold')
ax3.set_ylabel('Time (s)', fontweight='bold')
ax3.set_title('(3) Threads vs. Execution Time ($N=10^9$)', fontweight='bold')
ax3.set_xticks(threads_list)
ax3.grid(True, ls="--", alpha=0.5)

ax4 = fig.add_subplot(gs[1, 2:4])
ax4.plot(threads_list, speedups, marker='^', color='#ff7f0e', linewidth=2, label='Actual')
ax4.plot(threads_list, threads_list, linestyle='--', color='gray', label='Ideal')
ax4.set_xlabel('Threads ($p$)', fontweight='bold')
ax4.set_ylabel('Speedup ($S_p$)', fontweight='bold')
ax4.set_title('(4) Threads vs. Speedup ($N=10^9$)', fontweight='bold')
ax4.set_xticks(threads_list)
ax4.legend(frameon=True)
ax4.grid(True, ls="--", alpha=0.5)

ax5 = fig.add_subplot(gs[1, 4:])
ax5.plot(threads_list, eff_percent, marker='D', color='#9467bd', linewidth=2, label='Actual')
ax5.axhline(y=100, linestyle='--', color='gray', label='Ideal 100%')
ax5.set_xlabel('Threads ($p$)', fontweight='bold')
ax5.set_ylabel('Efficiency (%)', fontweight='bold')
ax5.set_title('(5) Threads vs. Efficiency ($N=10^9$)', fontweight='bold')
ax5.set_xticks(threads_list)
ax5.set_ylim(0, 115)
ax5.legend(frameon=True)
ax5.grid(True, ls="--", alpha=0.5)

fig.suptitle('Monte Carlo $\\pi$ Estimation (Exact PDF Specifications) - Analysis', fontsize=16, fontweight='bold', y=0.98)
plt.savefig(os.path.join(PLOTS_DIR, "all_5_plots_combined.png"))
plt.close()

print("\n--- All plots successfully generated in:", PLOTS_DIR)
