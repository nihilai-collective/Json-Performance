
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1593.94 | 0.107897 | 162.666ms | 2632 | 160 | 461.921 | 1574.76 | 0.0805032 | 1(Win) | true |
| Jsonifier (two-stage) | 1426.68 | 0.0418626 | 180.423ms | 2632 | 640 | 347.178 | 1759.38 | 0.0369312 | 2(Loss) | true |
| Glaze | 1195.46 | 0.084314 | 214.569ms | 2632 | 640 | 2005.78 | 2099.67 | 0.0777046 | 3(Loss) | true |
| simdjson (ondemand) | 871.318 | 0.923827 | 303.33ms | 2632 | 80 | 56661.7 | 2880.78 | 0.785425 | 4(Loss) | true |
