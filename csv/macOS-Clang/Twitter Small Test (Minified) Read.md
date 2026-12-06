
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2248.8 | 0.169028 | 133.097ms | 2889 | 160 | 686.166 | 1225.17 | 0.117702 | 1(Win) | true |
| Jsonifier (two-stage) | 1902.55 | 0.144908 | 149.213ms | 2889 | 2560 | 11273.3 | 1448.15 | 0.333659 | 2(Loss) | true |
| Glaze | 1790.35 | 0.501019 | 169.224ms | 2889 | 30 | 1783.4 | 1538.9 | 0.184454 | 3(Loss) | true |
| simdjson (ondemand) | 850.879 | 0.0473416 | 328.65ms | 2889 | 640 | 1503.92 | 3238.02 | 0.109465 | 4(Loss) | true |
