
----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1591.65 | 0.0734996 | 296.114ms | 4630 | 40 | 166.302 | 2774.18 | 0.0111157 | 1.54115 | 1(Win) | true |
| Glaze | 1478.97 | 0.0919958 | 310.281ms | 4630 | 40 | 301.743 | 2985.53 | 0.0444005 | 1.6584 | 2(Loss) | true |
| simdjson (reflection) | 1286.76 | 0.0540924 | 350.062ms | 4630 | 30 | 103.362 | 3431.5 | 0.42752 | 1.90909 | 3(Loss) | true |
