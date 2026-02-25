import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

data_file = pd.read_csv('convergence_output/output.csv')

depth = data_file['Depth']

## Absolute Errors
call_error = data_file['Call error']
put_error = data_file['Put error']

## Numerical Values
call_num = data_file['Call Numerical']
put_num = data_file['Put Numerical']

## Real Values
call_BS = data_file['Call BS']
put_BS = data_file['Put BS']

## Relative Errors
call_rel_error = call_error / call_BS
put_rel_error = put_error / put_BS

## Threshold value
epsilon = 5e-5

## Depths where call_rel_error drops below threshold
call_depths = depth[call_rel_error < epsilon]
print(f"Depths where Call Relative Error < {epsilon}:")
print(call_depths.values)

## Depths where put_rel_error drops below threshold
put_depths = depth[put_rel_error < epsilon]
print(f"Depths where Put Relative Error < {epsilon}:")
print(put_depths.values)

## Absoulte Error vs Log(Depth) Plot
plt.figure()
log_depth = np.log10(depth)
log_call_error = np.log10(call_error)
plt.plot(log_depth, log_call_error, label='Call absolute error', color='#1f77b4', linewidth=2.5, marker='o', markersize=4)

## Regression line
z = np.polyfit(log_depth, log_call_error, 1)
p = np.poly1d(z)
plt.plot(log_depth, p(log_depth), "--", linewidth=2, color='#ff7f0e', label=f'Regression (slope={z[0]:.2f})')
plt.xlabel('$log_{10}$(Depth)')
plt.ylabel('$log_{10}$(Absolute error)')
plt.title('Call Option: Convergence to Black-Scholes')
plt.grid(True, linestyle='--', alpha=0.3)
plt.legend()
plt.tight_layout()
plt.show()

plt.figure()
log_depth = np.log10(depth)
log_put_error = np.log10(put_error)
plt.plot(log_depth, log_put_error, label='Put absolute error', color='#2ca02c', linewidth=1.5, marker='s', markersize=2)
z = np.polyfit(log_depth, log_put_error, 1)
p = np.poly1d(z)
plt.plot(log_depth, p(log_depth), "--", linewidth=2, color='#d62728', label=f'Regression (slope={z[0]:.2f})')
plt.xlabel('$log_{10}$(Depth)')
plt.ylabel('$log_{10}$(Absolute error)')
plt.title('Put Option: Convergence to Black-Scholes')
plt.grid(True, linestyle='--', alpha=0.3)
plt.legend()
plt.tight_layout()
plt.show()


## Relative Error vs Log(Depth) Plot
plt.figure()
plt.plot(np.log10(depth), call_rel_error, label='Call relative error', color='#1f77b4', linewidth=1.5, marker='o', markersize=2)
plt.plot(np.log10(depth), put_rel_error, label='Put relative error', color='#2ca02c', linewidth=1.5, marker='s', markersize=2)
plt.xlabel('$log_{10}$(Depth)')
plt.ylabel('Relative error')
plt.title('Relative Error Convergence Analysis')
plt.grid(True, linestyle='--', alpha=0.3)
plt.legend()
plt.tight_layout()
plt.show()

## Call option convergence to Black-Scholes
plt.figure()
plt.plot(depth, call_num, label='Call Numerical (Binomial)', linestyle='-', color='#1f77b4', linewidth=1.5, marker='o', markersize=2, alpha=0.8)
plt.axhline(y=call_BS.iloc[0], color='#ff7f0e', linestyle='--', linewidth=1.5, label='Call BS (Analytical)')
plt.xlabel('Depth', fontsize=12)
plt.ylabel('Call Price', fontsize=12)
plt.title('Call Option: Binomial Tree Convergence to Black-Scholes')
plt.grid(True, linestyle='--', alpha=0.3)
plt.legend()
plt.tight_layout()
plt.show()

## Put option convergence to Black-Scholes
plt.figure()
plt.plot(depth, put_num, label='Put Numerical (Binomial)', linestyle='-', color='#2ca02c', linewidth=1.5, marker='s', markersize=2, alpha=0.8)
plt.axhline(y=put_BS.iloc[0], color='#d62728', linestyle='--', linewidth=1.5, label='Put BS (Analytical)')
plt.xlabel('Depth')
plt.ylabel('Put Price')
plt.title('Put Option: Binomial Tree Convergence to Black-Scholes')
plt.grid(True, linestyle='--', alpha=0.3)
plt.legend()
plt.tight_layout()
plt.show()

