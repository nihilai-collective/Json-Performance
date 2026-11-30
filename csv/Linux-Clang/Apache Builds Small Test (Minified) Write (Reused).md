
----
### Apache Builds Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11335.6 | 0.247623 | 750.867ms | 2632 | 4890 | 1470.2 | 221.433 | 0.241082 | 0.526028 | 1.7405 | 0.263678 | 0.000381882 | 3.07681e-05 | 7.69202e-06 | 1(Win) | true |
| Glaze | 3634.45 | 0.138255 | 795.496ms | 2632 | 4890 | 4458.27 | 690.634 | 0.180519 | 1.47134 | 4.30509 | 0.647416 | 0.000385145 | 4.05579e-05 | 7.38123e-06 | 2(Loss) | true |
