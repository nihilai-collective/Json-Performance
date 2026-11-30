
----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 18438.8 | 0.0662403 | 50.4159ms | 9249 | 640 | 64.2613 | 478.369 | 0.0333275 | 0.126357 | 1(Win) | true |
| Glaze | 3163.21 | 0.120433 | 276.61ms | 9249 | 80 | 902.227 | 2788.47 | 0.419609 | 0.774666 | 2(Loss) | true |
| simdjson (reflection) | 486.78 | 0.0565326 | 1733.56ms | 9249 | 40 | 4197.41 | 18120.2 | 0.280756 | 5.07743 | 3(Loss) | true |
