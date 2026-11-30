
----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1012.5 | 0.248918 | 522.499ms | 4604 | 40 | 4660.77 | 4336.52 | 0.291982 | 2.42972 | 1(Win) | true |
| Jsonifier (two-stage) | 824.282 | 0.12022 | 628.528ms | 4604 | 4890 | 200532 | 5326.71 | 0.221001 | 2.98746 | 2(Loss) | true |
| Glaze | 690.267 | 0.165166 | 716.869ms | 4604 | 4890 | 539740 | 6360.89 | 0.088564 | 3.57112 | 3(Loss) | true |
| simdjson (ondemand) | 559.128 | 0.258948 | 869.812ms | 4604 | 40 | 16540 | 7852.8 | 0.472115 | 4.41092 | 4(Loss) | true |
