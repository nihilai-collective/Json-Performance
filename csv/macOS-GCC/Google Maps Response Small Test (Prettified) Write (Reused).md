
----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 23497.2 | 3.00114 | 50.2108ms | 11521 | 1280 | 252075 | 467.6 | 3.22848 | 1(Win) | true |
| Glaze | 3193.14 | 0.314297 | 350.702ms | 11521 | 2560 | 299409 | 3440.9 | 0.323634 | 2(Loss) | true |
| simdjson (reflection) | 336.455 | 0.281887 | 3432.04ms | 11521 | 160 | 1.3558e+06 | 32656 | 1.22919 | 3(Loss) | true |
