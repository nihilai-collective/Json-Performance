
----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10376.4 | 1.78333 | 42.8129ms | 4390 | 4890 | 253165 | 403.475 | 0.217299 | 1(Win) | true |
| simdjson (reflection) | 8564.98 | 1.48135 | 51.0961ms | 4390 | 4890 | 256392 | 488.808 | 0.536442 | 2(Loss) | true |
| Glaze | 1865.13 | 0.288744 | 229.065ms | 4390 | 4890 | 205421 | 2244.69 | 0.324801 | 3(Loss) | true |
