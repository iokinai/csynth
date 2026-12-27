import matplotlib.pyplot as plt
import pandas as pd

df = pd.read_csv("output.csv")

sample_rate = 48000
duration = 0.02

samples = int(sample_rate * duration)
df = df.iloc[:samples]

time = df["sample"] / sample_rate

for column in df.columns[1:]:
    plt.plot(time, df[column], label=column)

plt.xlabel("Time (s)")
plt.ylabel("Amplitude")
plt.title("SoA Oscillators")
plt.legend()
plt.grid()
plt.show()
