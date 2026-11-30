
----
### CitmCatalog Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15584.6 | 0.0633502 | 45.2933ms | 6938 | 640 | 46.2969 | 424.559 | 0.124239 | 0.148664 | 1(Win) | true |
| Glaze | 3828.28 | 0.286487 | 178.065ms | 6960 | 40 | 986.917 | 1733.83 | 0.323548 | 0.636354 | 2(Loss) | true |
| simdjson (reflection) | 534.179 | 0.101628 | 1257.25ms | 6938 | 4890 | 774867 | 12386.5 | 0.713095 | 4.62471 | 3(Loss) | true |
