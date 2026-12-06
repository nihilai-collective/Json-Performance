
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1273.42 | 0.151359 | 139.155ms | 1811 | 160 | 674.261 | 1356.27 | 0.129324 | 1.90572 | 1(Win) | true |
| Glaze | 858.827 | 0.303832 | 205.315ms | 1811 | 2560 | 95572.6 | 2011 | 1.13005 | 2.84294 | 2(Loss) | true |
| simdjson (ondemand) | 371.562 | 0.214981 | 468.757ms | 1811 | 2560 | 255631 | 4648.22 | 0.467652 | 6.62394 | 3(Loss) | true |
