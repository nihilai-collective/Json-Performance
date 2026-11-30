
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 789.533 | 0.220846 | 226.675ms | 1811 | 80 | 1867.09 | 2187.5 | 0.568182 | 3.09148 | 1(Win) | true |
| Glaze | 401.419 | 0.101499 | 410.406ms | 1811 | 40 | 762.821 | 4302.5 | 0.213509 | 6.09872 | 2(Loss) | true |
| simdjson (ondemand) | 298.259 | 0.101333 | 594.49ms | 1811 | 160 | 5509.04 | 5790.62 | 0.0323694 | 8.26127 | 3(Loss) | true |
