
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1116.42 | 0.0867938 | 878.89ms | 1811 | 2560 | 4615.31 | 1547 | 0.0485077 | 4.64532 | 19.7311 | 3.80342 | 0.000562535 | 0.000103534 | 3.60212e-05 | 1(Win) | true |
| Glaze | 1006.39 | 0.116815 | 895.35ms | 1811 | 320 | 1286.01 | 1716.13 | 0.279385 | 5.14529 | 25.5572 | 3.73606 | 0.00101636 | 0.000184636 | 0.000113887 | 2(Loss) | true |
| simdjson (ondemand) | 426.569 | 0.282476 | 1129.16ms | 1811 | 40 | 5232.15 | 4048.82 | 0.0409752 | 11.9751 | 57.8984 | 11.5185 | 0.000648813 | 0.000317504 | 0.000262286 | 3(Loss) | true |
| simdjson (reflection) | 422.127 | 0.106756 | 1134.66ms | 1811 | 640 | 12210 | 4091.43 | 0.238763 | 12.0896 | 60.0503 | 11.9464 | 0.00130539 | 0.000166517 | 5.9532e-05 | 4(Loss) | true |
