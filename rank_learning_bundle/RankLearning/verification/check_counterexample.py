#!/usr/bin/env python3
"""Exact polynomial checks for the 3 x 3 counterexample.

Run with Python 3 and SymPy. This file only checks the algebra.
The trajectory argument and all limiting statements are proved in the paper.
"""
import sympy as sp


def scalar_product(left, right):
    return sp.trace(left.T * right)


def square_norm(matrix):
    return scalar_product(matrix, matrix)


def cost(matrix):
    a, b, c = matrix.diagonal()
    off = matrix - sp.diag(a, b, c)
    return ((a - 1)**2 + (b - 2*a)**2 + (c - 3*a)**2 + square_norm(off)) / 2


def check(label, expression):
    terms = list(expression) if isinstance(expression, sp.MatrixBase) else [expression]
    for term in terms:
        err = sp.expand(term)
        if err != 0:
            raise ArithmeticError(f"{label} failed with discrepancy {err}")
    print(f"PASS  {label}")


def main():
    A = sp.Matrix(3, 3, lambda i, j: sp.Symbol(f"a{i+1}{j+1}", real=True))
    a, b, c = A.diagonal()
    E = sp.diag(1, 0, 0)
    P = sp.eye(3) - E
    loss = cost(A)
    B = -A.applyfunc(lambda v: sp.diff(loss, v))
    check("matrix gradient", B + A - sp.diag(1 - 13*a + 2*b + 3*c, 2*a, 3*a))
    H = sp.hessian(loss, list(A))
    minors = [H[:k, :k].det() for k in range(1, H.rows+1)]
    if not all(v.is_positive for v in minors):
        raise ArithmeticError(f"nonpositive leading minor in {minors}")
    print(f"PASS  positive definite Hessian, leading minors {minors}")
    check("unique optimum has zero cost", cost(sp.diag(1, 2, 3)))
    check("negative gradient at zero", B.subs(dict.fromkeys(A, 0)) - E)
    check("g derivative / 2", scalar_product(B, E*A - A*P)
          - a*(1 - 14*a) - square_norm(P*A*P))
    check("R derivative / 2", scalar_product(B, P*A + A*P)
          + square_norm(P*A) + square_norm(A*P) - 2*a*(2*b + 3*c))
    h = sp.Rational(1, 14)
    B_end = B.subs(dict(zip(A, h*E)))
    check("width-one stationarity at hE", (B_end*E).row_join(E*B_end))
    s = sp.Symbol("s", real=True)
    u = sp.Matrix([1, s, 0])
    check("rank-one descent curve", cost(h*u*u.T) - cost(h*E) - h**2*(-s**2 + s**4/2))
    check("axial ascent curve", cost((h+s)*E) - cost(h*E) - 7*s**2)


if __name__ == "__main__":
    main()
