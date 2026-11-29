import unittest
import numpy as np
from collision103 import triangulate

class TestCollision(unittest.TestCase):
    def test_radial(self):
        rng=np.random.default_rng(103); count=0
        for n in range(3,33):
            for repeat in range(8):
                angles=np.arange(n)*2*np.pi/n
                radii=rng.uniform(.25,1,n)
                p=np.column_stack((np.cos(angles)*radii,np.sin(angles)*radii,np.zeros(n)))
                rotation,_=np.linalg.qr(rng.normal(size=(3,3)))
                for order in (p,p[::-1]):
                    v=(order@rotation)*rng.uniform(10,500)+rng.uniform(-10000,10000,3)
                    f=triangulate(v)
                    self.assertEqual(len(f),n-2)
                    # Independently compare 3D oriented vector areas.
                    expected=np.cross(v-v[0],np.roll(v-v[0],-1,axis=0)).sum(0)
                    tri=v[f]; actual=np.cross(tri[:,1]-tri[:,0],tri[:,2]-tri[:,0])
                    np.testing.assert_allclose(actual.sum(0),expected,rtol=1e-8,atol=1e-6)
                    self.assertTrue(np.all(actual@expected>0));count+=1
        print(f'{count} rotated/translated convex and concave polygons passed')
    def test_concave(self):
        p=np.array([[0,0,0],[4,0,0],[4,4,0],[3,4,0],[3,1,0],[1,1,0],[1,4,0],[0,4,0]],float)
        f=triangulate(p); t=p[f]; self.assertAlmostEqual(np.cross(t[:,1]-t[:,0],t[:,2]-t[:,0])[:,2].sum()/2,10)
    def test_collinear(self):
        p=[[0,0,0],[1,0,0],[2,0,0],[2,2,0],[0,2,0]]
        self.assertEqual(len(triangulate(p)),2)
    def test_invalid(self):
        cases=[[[0,0,0],[2,2,0],[0,2,0],[2,0,0]],[[0,0,0],[1,0,0],[1,0,0],[0,1,0]],[[0,0,0],[1,0,0],[2,0,0]],[[0,0,0],[2,0,0],[2,2,1],[0,2,0]],[[0,0,0],[2,0,0],[1,0,0],[2,2,0],[0,2,0]],[[0,0,0],[1,0,0],[float('nan'),1,0]],[[0,0,0],[1,0,0]]]
        for p in cases:
            with self.subTest(p=p),self.assertRaises(ValueError):triangulate(p)
if __name__=='__main__':unittest.main()
