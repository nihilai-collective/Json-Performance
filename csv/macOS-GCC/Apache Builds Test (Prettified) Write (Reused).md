
----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12911 | 0.293733 | 1018.11ms | 136037 | 2560 | 2.23017e+06 | 10048.4 | 0.778273 | 1(Win) | true |
| Glaze | 4869.87 | 0.462871 | 2672.6ms | 136076 | 640 | 9.73711e+06 | 26648 | 0.659092 | 2(Loss) | true |
| simdjson (reflection) | 355.341 | 0.281 | 9548.94ms | 136037 | 640 | 6.73623e+08 | 365100 | 2.72932 | 3(Loss) | true |
