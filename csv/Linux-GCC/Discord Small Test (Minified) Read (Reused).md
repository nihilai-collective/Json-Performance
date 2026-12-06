
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2804.76 | 0.0972992 | 188.041ms | 4857 | 40 | 103.281 | 1651.47 | 0.367507 | 0.868391 | 1(Win) | true |
| Jsonifier (two-stage) | 2310.18 | 0.159492 | 227.934ms | 4857 | 30 | 306.792 | 2005.03 | 0.234961 | 1.05545 | 2(Loss) | true |
| Glaze | 2054.42 | 0.0506874 | 250.887ms | 4857 | 80 | 104.484 | 2254.65 | 0.0776777 | 1.19051 | 3(Loss) | true |
| simdjson (reflection) | 1817.21 | 0.0892696 | 277.541ms | 4857 | 80 | 414.214 | 2548.96 | 0.0152 | 1.34809 | 4(Loss) | true |
| simdjson (ondemand) | 1522.53 | 0.0905793 | 323.111ms | 4857 | 40 | 303.754 | 3042.3 | 0.177813 | 1.61114 | 5(Loss) | true |
