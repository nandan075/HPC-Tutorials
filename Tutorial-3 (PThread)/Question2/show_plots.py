import os
import matplotlib.pyplot as plt
import matplotlib.image as mpimg

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
combined_plot = os.path.join(BASE_DIR, "plots", "all_3_plots_combined.png")

if os.path.exists(combined_plot):
    img = mpimg.imread(combined_plot)
    plt.figure(figsize=(16, 6))
    plt.imshow(img)
    plt.axis('off')
    plt.title("Question 2: Parallel Edge Detection - Performance Plots", fontsize=14, fontweight='bold')
    plt.tight_layout()
    plt.show()
else:
    print("Plot image not found. Please run 'python generate_plots.py' first.")
