
----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13487.4 | 0.185078 | 38.6849ms | 4669 | 80 | 29.8669 | 330.137 | 0.193475 | 0.168711 | 1(Win) | true |
| simdjson (reflection) | 8899.01 | 0.0523574 | 52.1688ms | 4669 | 640 | 43.9239 | 500.359 | 0.190852 | 0.262124 | 2(Loss) | true |
| Glaze | 2083.89 | 0.215538 | 217.143ms | 4669 | 2560 | 54298.4 | 2136.73 | 0.0583933 | 1.17287 | 3(Loss) | true |
