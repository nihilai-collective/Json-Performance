
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1198.99 | 0.443166 | 149.995ms | 1811 | 30 | 1222.53 | 1440.47 | 0.0693738 | 2.02619 | 1(Win) | true |
| Glaze | 837.871 | 0.267659 | 214.692ms | 1811 | 40 | 1217.6 | 2061.3 | 0.101774 | 2.91438 | 2(Loss) | true |
| simdjson (ondemand) | 358.976 | 0.192478 | 484.365ms | 1811 | 2560 | 219538 | 4811.2 | 0.145922 | 6.85725 | 3(Loss) | true |
