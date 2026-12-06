
----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1840.47 | 0.0693979 | 241.113ms | 4630 | 40 | 110.881 | 2399.12 | 0.0905759 | 1.33002 | 1(Win) | true |
| Glaze | 1431.21 | 0.0632492 | 312.921ms | 4630 | 80 | 304.619 | 3085.16 | 0.000405163 | 1.71468 | 2(Loss) | true |
| simdjson (reflection) | 1291.95 | 0.2674 | 346.907ms | 4630 | 1280 | 106906 | 3417.71 | 0.0304573 | 1.9012 | 3(Loss) | true |
