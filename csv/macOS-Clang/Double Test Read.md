
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 858.188 | 0.224931 | 211.651ms | 1811 | 30 | 614.741 | 2012.5 | 0.0696136 | 1(Win) | true |
| Glaze | 762.56 | 0.148152 | 242.565ms | 1811 | 160 | 1801.44 | 2264.88 | 0.0828546 | 2(Loss) | true |
| simdjson (ondemand) | 260.767 | 0.223551 | 667.951ms | 1811 | 4890 | 1.07199e+06 | 6623.16 | 0.537445 | 3(Loss) | true |
