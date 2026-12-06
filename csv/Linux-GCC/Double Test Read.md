
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1354.26 | 0.0387546 | 131.285ms | 1811 | 160 | 39.0841 | 1275.31 | 0.000980162 | 1.79234 | 1(Win) | true |
| Glaze | 1099.12 | 0.0647938 | 160.769ms | 1811 | 40 | 41.4641 | 1571.35 | 0.151905 | 2.21552 | 2(Loss) | true |
| simdjson (ondemand) | 382.594 | 0.0424308 | 457.034ms | 1811 | 80 | 293.504 | 4514.2 | 0.310274 | 6.43226 | 3(Loss) | true |
| simdjson (reflection) | 366.061 | 0.148077 | 475.12ms | 1811 | 2560 | 124952 | 4718.08 | 0.0404116 | 6.72702 | 4(Loss) | true |
