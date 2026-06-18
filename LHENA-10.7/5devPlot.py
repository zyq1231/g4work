# -*- coding: utf-8 -*-
import matplotlib.pyplot as plt
import numpy as np

filename = input("请输入文件名：")

filenamefinal = filename + 'Eff.txt'

# 选择要读取的列索引（假设第二列的索引为1）
column_index = 3
# 从txt文件中读取指定列的double类型数据
totaldata_points = []
data_points = []


with open(filenamefinal, 'r') as file:
    for line in file:
        try:
            values = line.strip().split()  # 将行拆分为多个值
            value = float(values[column_index])  # 选择指定列的值
            totaldata_points.append(value)
        except (ValueError, IndexError):
            pass  # 忽略无法转换为float的数据或索引超出范围的情况
        except FileNotFoundError:
             print("文件未找到")
        except Exception as e:
             print("发生了错误：", e)



# 将数据点转换为NumPy数组（可选）
totaldata_points = np.array(totaldata_points)
data_points = totaldata_points [:16]

# # 打印数据点
# print(data_points)

mean_value = np.mean(data_points)
mean_value_one = '{:.1f}'.format(mean_value)
mean_value_one = float(mean_value_one)

deviations = data_points - mean_value
percentage_deviations = abs(deviations / mean_value) * 100

# Custom x-axis ticks
custom_ticks = [0.2, 0.4, 0.6, 0.8, 1.0, 1.2, 1.4, 1.6, 1.8, 2.0, 2.5, 3.0, 3.5, 4.0, 4.5, 5.0]

# Plot the chart
plt.figure(figsize=(16, 9))
plt.scatter(custom_ticks, data_points, label='Data Points', color='blue')
plt.axhline(y=mean_value, color='red', linestyle='--', label='Mean Value', linewidth=2.5)


for i, deviation in enumerate(deviations):
    plt.plot([custom_ticks[i], custom_ticks[i]], [mean_value, data_points[i]], color='black', linestyle='-', linewidth=2)
    if data_points[i] > mean_value:
        plt.text(custom_ticks[i], data_points[i] + 0.05, f'{deviation:.2f}\n {percentage_deviations[i]:.2f}%', ha='center', va='bottom', fontsize=8)
    else:
        plt.text(custom_ticks[i], data_points[i] - 0.05, f'{deviation:.2f}\n {percentage_deviations[i]:.2f}%', ha='center', va='top', fontsize=8)

plt.text(2.5, mean_value_one+1.6, f'Mean Value: {mean_value:.2f}', ha='center', va='bottom', fontsize=16, color='green')
plt.xlabel('Energy(MeV)', fontsize=14)
plt.ylabel('Efficiency(%)', fontsize=14)
plt.title('Data Points with Mean Value, Deviation, and Percentage Deviation')
plt.legend()
# plt.grid(True)
plt.xlim(0, 5.2)
plt.xticks(np.arange(0, 5.2, 0.2))
plt.ylim(mean_value_one-2, mean_value_one+2)
plt.yticks(np.arange(mean_value_one-2, mean_value_one+2, 0.4))

# plt.tight_layout()
# plt.subplots_adjust(bottom=0.15)  # 增加底部边距

plt.show()