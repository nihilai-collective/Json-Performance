
----
### Canada Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 2108.95 | 0.388963 | 216.461ms | 4630 | 2560 | 169779 | 2093.7 | 0.0908309 | 1(Win) | true |
| Jsonifier | 1988.94 | 0.285336 | 224.894ms | 4630 | 4890 | 196217 | 2220.03 | 0.0257673 | 2(Loss) | true |
| Glaze | 1757.77 | 0.802755 | 255.551ms | 4630 | 640 | 260247 | 2512 | 0.25413 | 3(Loss) | true |
