
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 882.464 | 0.241583 | 7676.07ms | 2251027 | 160 | 5.52613e+09 | 2.43267e+06 | 0.414272 | 2.80553 | 1(Win) | true |
| Glaze | 806.56 | 0.067426 | 8284.05ms | 2251027 | 30 | 9.66195e+07 | 2.66161e+06 | 0.071806 | 3.06957 | 2(Loss) | true |
| Jsonifier (two-stage) | 784.499 | 0.0601634 | 8545.93ms | 2251027 | 30 | 8.13135e+07 | 2.73646e+06 | 0.0751624 | 3.15588 | 3(Loss) | true |
| simdjson (reflection) | 741.157 | 0.234768 | 9045.22ms | 2251027 | 160 | 7.3984e+09 | 2.89648e+06 | 0.253479 | 3.34044 | 4(Loss) | true |
| simdjson (ondemand) | 729.759 | 0.0883413 | 9147.65ms | 2251027 | 160 | 1.08056e+09 | 2.94172e+06 | 0.00547757 | 3.39261 | 5(Loss) | true |
