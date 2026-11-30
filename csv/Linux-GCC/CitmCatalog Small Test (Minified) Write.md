
----
### CitmCatalog Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 7464.72 | 0.242491 | 761.647ms | 3223 | 160 | 159.516 | 411.762 | 0.248312 | 0.757741 | 2.25411 | 0.309339 | 0.00031027 | 1.93919e-05 | 0 | 1(Win) | true |
| simdjson (reflection) | 7301.51 | 0.308857 | 758.041ms | 3223 | 4890 | 8266.46 | 420.967 | 0.243481 | 0.771608 | 2.46665 | 0.315545 | 0.000310651 | 4.58743e-05 | 1.12306e-05 | 2(Loss) | true |
| Glaze | 3461.74 | 0.145086 | 810.536ms | 3223 | 640 | 1062.09 | 887.905 | 0.0687593 | 1.55669 | 4.95408 | 0.757059 | 0.000315603 | 9.64746e-05 | 3.24814e-05 | 3(Loss) | true |
