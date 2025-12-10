import gymnasium as gym
env = gym.make("FrozenLake-v1", render_mode="human")

# Random agent
observation, info = env.reset()
for _ in range(200):
    action = env.action_space.sample()  # Random action
    observation, reward, done, truncated, info = env.step(action)
    if done:
        observation, info = env.reset()
env.close()