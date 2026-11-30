
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2571.93 | 0.0397751 | 107.445ms | 2632 | 320 | 48.2197 | 975.947 | 0.00672379 | 0.934914 | 1(Win) | true |
| Glaze | 2370.44 | 0.0804747 | 127.085ms | 2632 | 160 | 116.186 | 1058.91 | 0.0678306 | 1.01781 | 2(Loss) | true |
| Jsonifier (two-stage) | 2319.52 | 0.087189 | 117.747ms | 2632 | 80 | 71.2177 | 1082.15 | 0.161454 | 1.04006 | 3(Loss) | true |
| simdjson (ondemand) | 1995.08 | 0.299071 | 138.735ms | 2632 | 30 | 424.74 | 1258.13 | 0.0132489 | 1.21435 | 4(Loss) | true |
| simdjson (reflection) | 1930.88 | 0.114209 | 141.389ms | 2632 | 80 | 176.34 | 1299.96 | 0.0759061 | 1.25492 | 5(Loss) | true |
