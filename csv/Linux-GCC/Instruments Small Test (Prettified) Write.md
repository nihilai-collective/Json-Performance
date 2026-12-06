
----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 20673.9 | 0.190939 | 45.1071ms | 9249 | 80 | 53.0911 | 426.65 | 0.181978 | 0.112147 | 1(Win) | true |
| Glaze | 3313.54 | 0.176922 | 270.996ms | 9249 | 30 | 665.413 | 2661.97 | 0.0763263 | 0.739864 | 2(Loss) | true |
| simdjson (reflection) | 530.452 | 0.124453 | 1648.63ms | 9249 | 1280 | 548175 | 16628.3 | 0.369283 | 4.65969 | 3(Loss) | true |
