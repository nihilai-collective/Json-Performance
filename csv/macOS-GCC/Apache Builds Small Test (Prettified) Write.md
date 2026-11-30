
----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9244.91 | 3.61985 | 43.7911ms | 3643 | 1280 | 236867 | 375.8 | 0.0531915 | 1(Win) | true |
| Glaze | 3609.61 | 2.85801 | 102.164ms | 3682 | 40 | 30919.5 | 972.8 | 0 | 2(Loss) | true |
| simdjson (reflection) | 324.15 | 0.745943 | 1075.3ms | 3643 | 640 | 4.09089e+06 | 10718 | 2.02925 | 3(Loss) | true |
