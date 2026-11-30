
----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 27524.1 | 0.0731006 | 752.639ms | 11521 | 4890 | 416.394 | 399.188 | 0.0130066 | 0.206466 | 0.773284 | 0.0854961 | 8.68513e-05 | 1.19103e-05 | 7.02904e-06 | 1(Win) | true |
| Glaze | 7197.26 | 0.189293 | 869.787ms | 11521 | 640 | 5344.33 | 1526.59 | 0.11481 | 0.741487 | 3.64795 | 0.607847 | 0.000338512 | 5.01801e-06 | 1.35622e-07 | 2(Loss) | true |
| simdjson (reflection) | 512.872 | 0.305946 | 2876.33ms | 11521 | 640 | 2.74936e+06 | 21423 | 0.310953 | 9.85319 | 38.0984 | 7.01576 | 0.0144197 | 0.000124637 | 7.75757e-05 | 3(Loss) | true |
