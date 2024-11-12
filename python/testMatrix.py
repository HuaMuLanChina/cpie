
import numpy as np

#matrix 3x4 4x5 35
# m34 = np.arange(12).reshape(3,4)
# m45 = np.arange(20).reshape(4,5)

# m43 = m34.transpose()
# m431 = m43.reshape(4,3,1)
# m415 = m45.reshape(4,1,5)

# m435 = m431*m415

# r0 = np.sum(m435,axis=0)
# r1 = np.matmul(m34,m45)

# print(r0==r1)
# print(np.all(r0==r1))
#---------------------------------------------
# m34 = np.random.rand(3,4)
# m45 = np.random.rand(4,5)

# m43 = m34.transpose()
# m431 = m43.reshape(4,3,1)
# m415 = m45.reshape(4,1,5)

# m435 = m431*m415

# r0 = np.sum(m435,axis=0)
# r1 = np.matmul(m34,m45)

# print(r0)
# print(r1)
# print(r0==r1)
# print(np.sum(np.abs(r0-r1)))
# print(np.allclose(r0,r1))
#---------------------------------------------
# m34546 = np.random.rand(3,4,5,4,6)
# m31565 = np.random.rand(3,1,5,6,5)

# m34564 = m34546.swapaxes(-1,-2)
# m345641 = m34564.reshape(3,4,5,6,4,1)
# m315615 = m31565.reshape(3,1,5,6,1,5)

# m345645 = m345641 * m315615

# r0 = np.sum(m345645,axis=-3)

# r1 = np.matmul(m34546,m31565)

# print(r0.shape)
# print(r1.shape)
# print(np.sum(np.abs(r0-r1)))
# print(np.allclose(r0,r1))
#---------------------------------------------
# m34465 = np.random.rand(3,4,4,6,5)
# m31655 = np.random.rand(3,1,6,5,5)

# m34645 = m34465.swapaxes(-2,-3)
# m346415 = m34645.reshape(3,4,6,4,1,5)
# m316155 = m31655.reshape(3,1,6,1,5,5)

# m346455 = m346415 * m316155

# r0 = np.sum(m346455,axis=2)
# print(r0.shape)
#---------------------------------------------
# r1 = m34465@m31655
# print(np.sum(np.abs(r0-r1)))
# print(np.allclose(r0,r1))
#---------------------------------------------
# m34456 = np.random.rand(3,4,4,5,6)
# m31655 = np.random.rand(3,1,6,5,5)

# m34654 = m34456.swapaxes(-1,-3)
# m346541 = m34654.reshape(3,4,6,5,4,1)
# m316515 = m31655.reshape(3,1,6,5,1,5)

# m346545 = m346541 * m316515
# print(m346545.shape)
# r = np.sum(m346545,axis=2)
# print(r.shape)
