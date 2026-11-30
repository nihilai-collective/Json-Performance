
----
### Google Maps Response Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11237.4 | 0.170602 | 751.421ms | 4390 | 160 | 64.6376 | 372.562 | 0.387336 | 0.507158 | 2.00592 | 0.249886 | 0.00022779 | 4.27107e-05 | 4.27107e-06 | 1(Win) | true |
| simdjson (reflection) | 8411.99 | 0.327086 | 768.464ms | 4390 | 4890 | 12958.8 | 497.698 | 0.767777 | 0.656975 | 2.45854 | 0.375171 | 0.000228722 | 3.2049e-05 | 1.13196e-05 | 2(Loss) | true |
| Glaze | 3883.75 | 0.13884 | 831.307ms | 4390 | 4890 | 10953.9 | 1077.99 | 0.0770989 | 1.36717 | 4.76492 | 0.753075 | 0.000228769 | 5.45952e-05 | 1.55587e-05 | 3(Loss) | true |
