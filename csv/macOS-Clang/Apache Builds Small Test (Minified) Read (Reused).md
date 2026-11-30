
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2099.21 | 0.107675 | 146.093ms | 2632 | 320 | 530.446 | 1195.72 | 0.0128077 | 1(Win) | true |
| Jsonifier (two-stage) | 1790.91 | 0.192598 | 174.864ms | 2632 | 80 | 582.933 | 1401.56 | 0.0330098 | 2(Loss) | true |
| Glaze | 1740.08 | 0.159853 | 168.845ms | 2632 | 4890 | 26000.8 | 1442.5 | 0.371196 | 3(Loss) | true |
| simdjson (ondemand) | 1243.71 | 0.145 | 229.334ms | 2632 | 160 | 1370.22 | 2018.21 | 0.463599 | 4(Loss) | true |
