
----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1873.2 | 0.0811935 | 240.338ms | 4630 | 30 | 109.89 | 2357.2 | 0.0254604 | 1.30598 | 1(Win) | true |
| Glaze | 1504.09 | 0.0602503 | 294.679ms | 4630 | 80 | 250.277 | 2935.66 | 0.307754 | 1.63032 | 2(Loss) | true |
| simdjson (reflection) | 1285.5 | 0.145354 | 342.864ms | 4630 | 4890 | 121893 | 3434.85 | 0.295443 | 1.9108 | 3(Loss) | true |
