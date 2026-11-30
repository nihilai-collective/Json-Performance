
----
### Double Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1309.89 | 0.054203 | 136.889ms | 1811 | 80 | 40.8606 | 1318.51 | 0.0180095 | 1.85017 | 1(Win) | true |
| Glaze | 882.301 | 0.0796261 | 200.94ms | 1811 | 40 | 97.1795 | 1957.5 | 0.230415 | 2.76721 | 2(Loss) | true |
| simdjson (ondemand) | 430.813 | 0.361138 | 402.868ms | 1811 | 1280 | 268296 | 4008.94 | 0.0756135 | 5.70684 | 3(Loss) | true |
