
----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16504 | 1.75665 | 42.9791ms | 6938 | 4890 | 242535 | 400.91 | 0.419868 | 1(Win) | true |
| Glaze | 2637.52 | 0.418283 | 253.45ms | 6960 | 2560 | 283667 | 2516.6 | 0.535315 | 2(Loss) | true |
| simdjson (reflection) | 339.41 | 0.405982 | 1996.36ms | 6938 | 40 | 250549 | 19494.4 | 0.109553 | 3(Loss) | true |
