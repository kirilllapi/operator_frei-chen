import matplotlib.pyplot as plt

threads = [2, 4, 8, 16]

data = {
    "739 × 415": {
        "Static": [0.0602, 0.0362, 0.0287, 0.0165],
        "Guided": [0.0597, 0.0315, 0.0186, 0.0107],
        "Dynamic": [0.0797, 0.0483, 0.0430, 0.0280]
    },
    "1000 × 667": {
        "Static": [0.1312, 0.0699, 0.0536, 0.0272],
        "Guided": [0.1298, 0.0681, 0.0395, 0.0218],
        "Dynamic": [0.1729, 0.0982, 0.0956, 0.0563]
    },
    "2048 × 536": {
        "Static": [0.6232, 0.3208, 0.1985, 0.1368],
        "Guided": [0.6127, 0.3168, 0.1858, 0.1028],
        "Dynamic": [0.8174, 0.4727, 0.4402, 0.2988]
    },
    "3000 × 2000": {
        "Static": [1.1773, 0.6045, 0.3673, 0.2288],
        "Guided": [1.1494, 0.5884, 0.3449, 0.1948],
        "Dynamic": [1.5703, 0.9706, 0.8091, 0.5540]
    }
}

fig, axes = plt.subplots(2, 2, figsize=(13, 9))
markers = {
    "Static": "o",
    "Guided": "s",
    "Dynamic": "^"
}

for ax, (size, results) in zip(axes.flat, data.items()):
    for schedule, times in results.items():
        ax.plot(
            threads,
            times,
            marker=markers[schedule],
            linewidth=2,
            markersize=6,
            label=schedule
        )

    ax.set_title(f"Размер изображения: {size}")
    ax.set_xlabel("Количество потоков")
    ax.set_ylabel("Время выполнения, с")
    ax.set_xticks(threads)
    ax.grid(True, linestyle="--", alpha=0.6)
    ax.legend()

fig.suptitle(
    "Время выполнения оператора Фрай-Чена (OpenMP)",
    fontsize=14
)

plt.tight_layout()
plt.savefig("OpenMP_all_images.png", dpi=300, bbox_inches="tight")
plt.show()










####################

import matplotlib.pyplot as plt

threads = [2, 4, 8, 16]

data = {
    "739 × 415": {
        "Static":  [0.0021, 0.0020, 0.0011, 0.0011],
        "Guided":  [0.0019, 0.0014, 0.0009, 0.0009],
        "Dynamic": [0.0041, 0.0045, 0.0044, 0.0032]
    },
    "1000 × 667": {
        "Static":  [0.0041, 0.0041, 0.0023, 0.0021],
        "Guided":  [0.0038, 0.0028, 0.0019, 0.0013],
        "Dynamic": [0.0089, 0.0089, 0.0086, 0.0070]
    },
    "2048 × 536": {
        "Static":  [0.0186, 0.0102, 0.0102, 0.0077],
        "Guided":  [0.0183, 0.0109, 0.0070, 0.0048],
        "Dynamic": [0.0417, 0.0427, 0.0408, 0.0312]
    },
    "3000 × 2000": {
        "Static":  [0.0321, 0.0214, 0.0169, 0.0128],
        "Guided":  [0.0310, 0.0176, 0.0129, 0.0091],
        "Dynamic": [0.0727, 0.0815, 0.0819, 0.0530]
    }
}

markers = {
    "Static": "o",
    "Guided": "s",
    "Dynamic": "^"
}

fig, axes = plt.subplots(2, 2, figsize=(13, 9))

for ax, (size, results) in zip(axes.flat, data.items()):

    for schedule, times in results.items():
        ax.plot(
            threads,
            times,
            marker=markers[schedule],
            linewidth=2,
            markersize=6,
            label=schedule
        )

    ax.set_title(f"Размер изображения: {size}")
    ax.set_xlabel("Количество потоков")
    ax.set_ylabel("Время выполнения, с")
    ax.set_xticks(threads)
    ax.grid(True, linestyle="--", alpha=0.6)
    ax.legend()

fig.suptitle(
    "Время построения карты направлений градиента (OpenMP)",
    fontsize=14
)

plt.tight_layout()
plt.savefig(
    "OpenMP_Direction_Map_all_images.png",
    dpi=300,
    bbox_inches="tight"
)
plt.show()

###########################


import matplotlib.pyplot as plt

chunks = [1, 2, 4, 8, 16, 32]

data = {
    "739 × 415": [0.0107, 0.0110, 0.0107, 0.0108, 0.0107, 0.0106],
    "1000 × 667": [0.0218, 0.0230, 0.0228, 0.0230, 0.0241, 0.0226],
    "2048 × 536": [0.1028, 0.1035, 0.1050, 0.1051, 0.1027, 0.1028],
    "3000 × 2000": [0.1948, 0.1961, 0.1949, 0.1930, 0.1916, 0.1924]
}

fig, axes = plt.subplots(2, 2, figsize=(13, 9))

for ax, (size, times) in zip(axes.flat, data.items()):
    ax.plot(
        chunks,
        times,
        marker="o",
        linewidth=2,
        markersize=6
    )

    min_index = times.index(min(times))
    ax.scatter(chunks[min_index], times[min_index],
               marker="*", s=150, label="Минимум", zorder=3)

    ax.set_title(f"Размер изображения: {size}")
    ax.set_xlabel("Размер блока итераций (chunk size)")
    ax.set_ylabel("Время выполнения, с")
    ax.set_xticks(chunks)
    ax.grid(True, linestyle="--", alpha=0.6)
    ax.legend()

fig.suptitle(
    "Время выполнения оператора Фрай-Чена (OpenMP, guided, 16 потоков)",
    fontsize=14
)

plt.tight_layout()
plt.savefig("Frei_Chen_Chunk_Size.png", dpi=300, bbox_inches="tight")
plt.show()




import matplotlib.pyplot as plt

chunks = [1, 2, 4, 8, 16, 32]

data = {
    "739 × 415": [0.0009, 0.0009, 0.0009, 0.0008, 0.0009, 0.0010],
    "1000 × 667": [0.0013, 0.0015, 0.0013, 0.0014, 0.0014, 0.0015],
    "2048 × 536": [0.0048, 0.0052, 0.0074, 0.0058, 0.0051, 0.0052],
    "3000 × 2000": [0.0091, 0.0103, 0.0105, 0.0093, 0.0089, 0.0103]
}

fig, axes = plt.subplots(2, 2, figsize=(13, 9))

for ax, (size, times) in zip(axes.flat, data.items()):
    ax.plot(
        chunks,
        times,
        marker="s",
        linewidth=2,
        markersize=6
    )

    min_index = times.index(min(times))
    ax.scatter(chunks[min_index], times[min_index],
               marker="^", s=150, label="Минимум", zorder=3)

    ax.set_title(f"Размер изображения: {size}")
    ax.set_xlabel("Размер блока итераций (chunk size)")
    ax.set_ylabel("Время выполнения, с")
    ax.set_xticks(chunks)
    ax.grid(True, linestyle="--", alpha=0.6)
    ax.legend()

fig.suptitle(
    "Время построения карты направлений градиента (OpenMP, guided, 16 потоков)",
    fontsize=14
)

plt.tight_layout()
plt.savefig("Direction_Map_Chunk_Size.png", dpi=300, bbox_inches="tight")
plt.show()
