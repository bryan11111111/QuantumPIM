import numpy as np

# min dim_in = 128 -> 256bit / 16bit
# min dim_out = 8 PIM block
BATCH = 1
DIM_IN = 1024 * 1024
DIM_OUT = DIM_IN

iroot2 = 0.7071067812

np.set_printoptions(precision=20)
np.random.seed(1113)

data_a = np.random.uniform(size=DIM_IN)
data_b = np.sqrt(1 - data_a)

np.save("hmd_input_a_" + str(DIM_IN), data_a)
np.save("hmd_input_b_" + str(DIM_IN), data_b)

for i in range(0, DIM_OUT):
    tmp_a = data_a[i]
    data_a[i] = (data_a[i] + data_b[i]) * iroot2
    data_b[i] = (tmp_a - data_b[i]) * iroot2

np.save("hmd_output_a_" + str(DIM_OUT), data_a)
np.save("hmd_output_b_" + str(DIM_OUT), data_b)

#print(data_a)
#print(data_b)

#print(data_a.shape)
#print(data_b.shape)