
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2810.42 | 0.0670748 | 770.193ms | 1811 | 4890 | 830.85 | 614.537 | 0.161211 | 1.94983 | 9.46107 | 2.46935 | 0.000607286 | 6.19933e-05 | 1.49055e-05 | 1(Win) | true |
| simdjson (stage-1) | 1300.67 | 0.0933985 | 840.494ms | 1811 | 2560 | 3937.53 | 1327.86 | 0.0186837 | 4.07107 | 19.6405 | 4.73385 | 0.0007256 | 3.94723e-05 | 6.47087e-06 | 2(Loss) | true |
