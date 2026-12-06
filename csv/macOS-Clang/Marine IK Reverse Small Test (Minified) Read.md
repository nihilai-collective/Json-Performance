
----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 628.877 | 0.0683946 | 717.106ms | 4604 | 30 | 684.075 | 6981.83 | 0.298929 | 1(Win) | true |
| Jsonifier (two-stage) | 533.01 | 0.108167 | 827.437ms | 4604 | 2560 | 203251 | 8237.59 | 0.196633 | 2(Loss) | true |
| Glaze | 384.848 | 0.0928373 | 1189.6ms | 4604 | 2560 | 287196 | 11409 | 0.00615569 | 3(Loss) | true |
| simdjson (ondemand) | 329.384 | 0.0901123 | 1339.87ms | 4604 | 2560 | 369381 | 13330.1 | 0.134176 | 4(Loss) | true |
