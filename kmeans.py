import numpy as np
from sklearn.datasets import make_blobs


# ----------------------------- 参数配置 ----------------------------- #
# 可以按照需要修改这些超参数
SEED = 149                # 随机种子, 保证可复现
N     = 1_000_000         # 数据点数量 (M)
DIM   = 100               # 数据维度  (N)
K     = 3                 # 聚类数目  (K)
STD   = 0.40              # 每个簇的方差(标准差)
EPS   = 0.1               # K-Means 收敛判定阈值 epsilon
# ------------------------------------------------------------------ #

np.random.seed(SEED)

# 1. 生成随机簇中心, 在完整 DIM 维空间中均匀取值
centers = np.random.uniform(-5.0, 5.0, size=(K, DIM))

# 2. 依据这些中心点, 生成高斯分布数据
X, labels = make_blobs(n_samples=N,
                       centers=centers,
                       cluster_std=STD,
                       n_features=DIM,
                       random_state=SEED)

# 3. 随机选取 K 个样本作为初始质心 (与真实中心不同, 更贴近实际场景)
init_idx  = np.random.choice(N, K, replace=False)
centroids = X[init_idx].astype(np.float64)

# 4. 初始化 clusterAssignments 为 make_blobs 返回的标签
assignments = labels.astype(np.int32)

# 5. 写二进制文件, 格式需严格匹配 readData() 中的读取顺序和数据类型
with open("data.dat", "wb") as f:
    f.write(np.array([N],    dtype=np.int32).tobytes())   # M
    f.write(np.array([DIM],  dtype=np.int32).tobytes())   # N
    f.write(np.array([K],    dtype=np.int32).tobytes())   # K
    f.write(np.array([EPS],  dtype=np.float64).tobytes()) # epsilon
    f.write(X.astype(np.float64).tobytes())               # data
    f.write(centroids.tobytes())                          # centroids
    f.write(assignments.tobytes())                        # assignments

print(f"已生成数据集 data.dat : 点数={N}, 维度={DIM}, 簇数={K}")