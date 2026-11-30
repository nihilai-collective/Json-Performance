
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2430.17 | 0.213931 | 118.236ms | 2889 | 30 | 176.478 | 1133.73 | 0.232812 | 0.992962 | 1(Win) | true |
| Glaze | 2052.93 | 0.307759 | 140.755ms | 2889 | 30 | 511.789 | 1342.07 | 0.0298137 | 1.18014 | 2(Loss) | true |
| Jsonifier (two-stage) | 1848 | 0.296687 | 151.826ms | 2889 | 160 | 3130.49 | 1490.89 | 0.897978 | 1.31395 | 3(Loss) | true |
| simdjson (ondemand) | 1027.13 | 0.089597 | 288.618ms | 2889 | 30 | 173.283 | 2682.4 | 0.373883 | 2.3884 | 4(Loss) | true |
