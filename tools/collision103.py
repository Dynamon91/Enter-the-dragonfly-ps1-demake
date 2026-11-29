"""Conservative collision triangulation; keep original vertices and winding.
Reject ambiguous, non-simple or non-planar polygons rather than invent surfaces.
"""
import numpy as np


def triangulate(vertices):
    v = np.asarray(vertices, dtype=np.float64)
    if v.ndim != 2 or v.shape[1] != 3 or not 3 <= len(v) <= 32 or not np.isfinite(v).all():
        raise ValueError('shape or nonfinite vertices')
    q = v - v.mean(axis=0)
    scale = float(np.max(np.linalg.norm(q, axis=1)))
    if not scale or not np.isfinite(scale):
        raise ValueError('zero or invalid extent')
    q /= scale
    eps = 1e-9
    _, sv, basis = np.linalg.svd(q, full_matrices=False)
    if sv[1] <= eps or np.max(np.abs(q @ basis[2])) > 1e-5:
        raise ValueError('degenerate or nonplanar polygon')
    p = q @ basis[:2].T
    n = len(p)
    def cross(a, b, c):
        x, y = b-a; u, w = c-a
        return x*w-y*u
    def orient(a,b,c):
        z=cross(a,b,c)
        return 1 if z>eps else -1 if z < -eps else 0
    def on(a,b,c):
        return np.all(c >= np.minimum(a,b)-eps) and np.all(c <= np.maximum(a,b)+eps)
    def intersects(a,b,c,d):
        x,y,z,w=orient(a,b,c),orient(a,b,d),orient(c,d,a),orient(c,d,b)
        return (x*y<0 and z*w<0) or (x==0 and on(a,b,c)) or (y==0 and on(a,b,d)) or (z==0 and on(c,d,a)) or (w==0 and on(c,d,b))
    for i in range(n):
        for j in range(i+1,n):
            if np.linalg.norm(p[i]-p[j]) <= eps:
                raise ValueError('duplicate vertex')
    for i in range(n):
        for j in range(i+1,n):
            if j==i+1 or (i==0 and j==n-1): continue
            if intersects(p[i],p[(i+1)%n],p[j],p[(j+1)%n]):
                raise ValueError('self-intersecting polygon')
    ids = list(range(n))
    # Collinear points may be removed from the index list, never the source vertices.
    changed=True
    while changed and len(ids)>3:
        changed=False
        for k,b in enumerate(ids):
            a,c=ids[k-1],ids[(k+1)%len(ids)]
            if abs(cross(p[a],p[b],p[c]))<=eps:
                if not on(p[a],p[c],p[b]): raise ValueError('backtracking edge')
                ids.pop(k);changed=True;break
    area=sum(cross(np.zeros(2),p[a],p[b]) for a,b in zip(ids,ids[1:]+ids[:1]))
    if abs(area)<=eps: raise ValueError('zero area')
    sign=1 if area>0 else -1
    faces=[]
    while len(ids)>3:
        for k,b in enumerate(ids):
            a,c=ids[k-1],ids[(k+1)%len(ids)]
            if sign*cross(p[a],p[b],p[c])<=eps: continue
            if any(min(sign*cross(p[a],p[b],p[d]),sign*cross(p[b],p[c],p[d]),sign*cross(p[c],p[a],p[d]))>=-eps for d in ids if d not in (a,b,c)): continue
            faces.append((a,b,c));ids.pop(k);break
        else: raise ValueError('no unambiguous ear')
    faces.append(tuple(ids))
    areas=[sign*cross(p[a],p[b],p[c]) for a,b,c in faces]
    if min(areas)<=eps or abs(sum(areas)-abs(area))>max(eps*n,abs(area)*1e-8):
        raise ValueError('triangle area mismatch')
    return np.asarray(faces,dtype=np.int32)
