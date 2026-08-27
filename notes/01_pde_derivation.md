# 01. Black-Scholes PDE Derivation

## 1. Geometric Brownian Motion
We assume the underlying stock price $S$ follows Geometric Brownian Motion (GBM):
$$dS = \mu S dt + \sigma S dX$$
where $\mu$ is the drift, $\sigma$ is the volatility, and $dX$ is a Wiener process (Standard Brownian Motion).

## 2. Ito's Lemma
For any twice-differentiable function $V(S, t)$ representing the option price, Ito's Lemma gives the differential:
$$dV = \left(\frac{\partial V}{\partial t} + \mu S \frac{\partial V}{\partial S} + \frac{1}{2}\sigma^2 S^2 \frac{\partial^2 V}{\partial S^2}\right)dt + \sigma S \frac{\partial V}{\partial S}dX$$

## 3. Delta-Hedging and the Risk-Free Portfolio
We construct a portfolio $\Pi$ by shorting one derivative $V$ and holding $\Delta$ shares of the underlying stock $S$:
$$\Pi = -V + \Delta S$$
The change in the portfolio value over time $dt$ is:
$$d\Pi = -dV + \Delta dS$$
Substitute $dV$ and $dS$ into the equation:
$$d\Pi = -\left(\frac{\partial V}{\partial t} + \mu S \frac{\partial V}{\partial S} + \frac{1}{2}\sigma^2 S^2 \frac{\partial^2 V}{\partial S^2}\right)dt - \sigma S \frac{\partial V}{\partial S}dX + \Delta(\mu S dt + \sigma S dX)$$
To eliminate the stochastic risk $dX$, we choose $\Delta = \frac{\partial V}{\partial S}$. This makes the portfolio risk-free:
$$d\Pi = -\left(\frac{\partial V}{\partial t} + \frac{1}{2}\sigma^2 S^2 \frac{\partial^2 V}{\partial S^2}\right)dt$$

## 4. No-Arbitrage Condition
Since the portfolio is risk-free, it must earn the risk-free interest rate $r$ to prevent arbitrage:
$$d\Pi = r\Pi dt = r\left(-V + \frac{\partial V}{\partial S}S\right)dt$$
Equating the two expressions for $d\Pi$:
$$-\left(\frac{\partial V}{\partial t} + \frac{1}{2}\sigma^2 S^2 \frac{\partial^2 V}{\partial S^2}\right)dt = r\left(-V + \frac{\partial V}{\partial S}S\right)dt$$
Dividing by $dt$ and rearranging yields the Black-Scholes PDE:
$$\frac{\partial V}{\partial t} + \frac{1}{2}\sigma^2 S^2 \frac{\partial^2 V}{\partial S^2} + rS \frac{\partial V}{\partial S} - rV = 0$$