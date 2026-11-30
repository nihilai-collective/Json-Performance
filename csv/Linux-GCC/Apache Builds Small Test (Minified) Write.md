
----
### Apache Builds Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11175.6 | 0.0806807 | 25.2026ms | 2632 | 1280 | 42.0317 | 224.602 | 0.164798 | 0.19504 | 1(Win) | true |
| simdjson (reflection) | 9133.71 | 0.0536502 | 31.3505ms | 2632 | 1280 | 27.8247 | 274.814 | 0.294815 | 0.244494 | 2(Loss) | true |
| Glaze | 4061.42 | 0.0788064 | 64.9771ms | 2632 | 320 | 75.9083 | 618.028 | 0.0863898 | 0.582475 | 3(Loss) | true |
