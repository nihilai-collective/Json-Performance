
----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16055.2 | 1.31308 | 58.0631ms | 9255 | 4890 | 254807 | 549.746 | 0.593889 | 1(Win) | true |
| Glaze | 2594.13 | 0.454129 | 362.56ms | 9255 | 1280 | 305590 | 3402.4 | 0.306604 | 2(Loss) | true |
| simdjson (reflection) | 345.145 | 0.145916 | 2643.62ms | 9255 | 1280 | 1.78225e+06 | 25572.6 | 0.245752 | 3(Loss) | true |
