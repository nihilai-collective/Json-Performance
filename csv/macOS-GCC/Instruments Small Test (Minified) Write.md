
----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12736.6 | 5.41511 | 38.3229ms | 4669 | 640 | 229370 | 349.6 | 0.45977 | 1(Win) | true |
| simdjson (reflection) | 8079.67 | 2.42243 | 56.9971ms | 4669 | 2560 | 456249 | 551.1 | 0.897107 | 2(Loss) | true |
| Glaze | 1888.66 | 0.928455 | 243.369ms | 4669 | 640 | 306649 | 2357.6 | 1.27148 | 3(Loss) | true |
