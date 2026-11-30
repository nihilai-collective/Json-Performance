
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1210.18 | 0.0912478 | 145.635ms | 1811 | 320 | 542.665 | 1427.15 | 0.101485 | 2.00693 | 1(Win) | true |
| Glaze | 849.772 | 0.0816072 | 213.528ms | 1811 | 30 | 82.5299 | 2032.43 | 0.0164034 | 2.87465 | 2(Loss) | true |
| simdjson (ondemand) | 429.858 | 0.13153 | 406.377ms | 1811 | 40 | 1117.11 | 4017.85 | 0.278284 | 5.72182 | 3(Loss) | true |
