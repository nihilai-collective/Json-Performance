
----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2449.83 | 0.0822739 | 723.256ms | 18245 | 40 | 1365.84 | 7102.45 | 0.26422 | 1.00683 | 1(Win) | true |
| simdjson (reflection) | 2240.95 | 0.1377 | 795.505ms | 18245 | 40 | 4572.46 | 7764.48 | 0.677862 | 1.10088 | 2(Loss) | true |
| Jsonifier | 2136.43 | 0.375155 | 826.341ms | 18245 | 320 | 298733 | 8144.34 | 0.00425927 | 1.15482 | 3(Loss) | true |
| simdjson (ondemand) | 1759.17 | 0.110017 | 1009.54ms | 18245 | 2560 | 303131 | 9890.92 | 0.191573 | 1.40344 | 4(Loss) | true |
| Glaze | 1705.22 | 0.107335 | 1028.05ms | 18245 | 4890 | 586565 | 10203.8 | 0.394454 | 1.44797 | 5(Loss) | true |
