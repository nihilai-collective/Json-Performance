
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3096.03 | 0.982346 | 168.98ms | 4669 | 1280 | 255492 | 1438.2 | 0.0139082 | 1(Win) | true |
| Jsonifier (two-stage) | 2010.25 | 0.558893 | 238.013ms | 4669 | 1280 | 196162 | 2215 | 0.243199 | 2(Loss) | true |
| Glaze | 1529.51 | 0.428868 | 309.876ms | 4669 | 2560 | 399054 | 2911.2 | 0.66198 | 3(Loss) | true |
| simdjson (reflection) | 1433.52 | 1.7554 | 342.326ms | 4669 | 30 | 89189.2 | 3106.13 | 0 | 4(Loss) | true |
| simdjson (ondemand) | 1162.34 | 0.725808 | 401.992ms | 4669 | 640 | 494768 | 3830.8 | 1.14575 | 5(Loss) | true |
