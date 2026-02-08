
import numpy as np
import pickle

# ==============================
# PARAMETERS
# ==============================
alpha = 0.1        # learning rate
gamma = 0.95       # discount factor
epsilon = 0.2      # exploration rate
episodes = 5000    # training episodes
transaction_cost = 0.1

ACTIONS = [0, 1, 2]  # HOLD, BUY, SELL

# ==============================
# STATE SPACE
# ==============================
price_trends = [-1, 0, 1]   # down, flat, up
holdings = [0, 1]

states = [(t, h) for t in price_trends for h in holdings]

# Initialize Q-table
Q = {state: np.zeros(len(ACTIONS)) for state in states}

# ==============================
# TRAINING LOOP
# ==============================
for _ in range(episodes):

    # Random market simulation
    prev_price = np.random.uniform(100, 200)
    price_change = np.random.choice([-5, -1, 0, 1, 5])
    curr_price = prev_price + price_change

    price_trend = 1 if curr_price > prev_price else -1 if curr_price < prev_price else 0
    holding = np.random.choice([0, 1])

    state = (price_trend, holding)

    # Epsilon-greedy action
    if np.random.rand() < epsilon:
        action = np.random.choice(ACTIONS)
    else:
        action = np.argmax(Q[state])

    # ==============================
    # REWARD FUNCTION (KEY PART)
    # ==============================
    reward = 0

    if action == 1:  # BUY
        reward = curr_price - prev_price
    elif action == 2:  # SELL
        reward = prev_price - curr_price
    else:  # HOLD
        reward = -0.05  # small penalty to avoid infinite holding

    # Penalize invalid actions
    if action == 1 and holding == 1:
        reward -= 1
    if action == 2 and holding == 0:
        reward -= 1

    # Transaction cost
    if action in [1, 2]:
        reward -= transaction_cost

    # ==============================
    # NEXT STATE
    # ==============================
    next_holding = holding
    if action == 1:
        next_holding = 1
    elif action == 2:
        next_holding = 0

    next_state = (price_trend, next_holding)

    # ==============================
    # Q-LEARNING UPDATE
    # ==============================
    Q[state][action] += alpha * (
        reward + gamma * np.max(Q[next_state]) - Q[state][action]
    )

# ==============================
# SAVE MODEL
# ==============================
with open("reinforcement.pkl", "wb") as f:
    pickle.dump(Q, f)

print("✅ Training complete. reinforcement.pkl saved.")
