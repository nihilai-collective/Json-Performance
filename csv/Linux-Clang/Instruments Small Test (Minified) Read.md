
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2569.68 | 0.131423 | 177.357ms | 4669 | 320 | 1659.51 | 1732.78 | 0.0131635 | 0.947814 | 1(Win) | true |
| Jsonifier (two-stage) | 2194.4 | 0.171012 | 211.167ms | 4669 | 40 | 481.651 | 2029.12 | 0.0998964 | 1.1126 | 2(Loss) | true |
| Glaze | 1560.52 | 0.0824644 | 292.369ms | 4669 | 40 | 221.464 | 2853.35 | 0.0927871 | 1.57076 | 3(Loss) | true |
| simdjson (ondemand) | 573.745 | 0.255656 | 781.514ms | 4669 | 1280 | 503888 | 7760.78 | 0.563777 | 4.29928 | 4(Loss) | true |
