
----
### Twitter Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11919.2 | 0.182026 | 750.565ms | 4300 | 160 | 62.7522 | 344.05 | 0 | 0.482275 | 1.10372 | 0.163721 | 0.000232558 | 1.88953e-05 | 7.26744e-06 | 1(Win) | true |
| Glaze | 3444.94 | 0.405991 | 841.065ms | 4300 | 320 | 7474.07 | 1190.38 | 0.429989 | 1.54537 | 3.58302 | 0.601628 | 0.000232558 | 4.86919e-05 | 7.26744e-07 | 2(Loss) | true |
| simdjson (reflection) | 525.157 | 0.0635798 | 1508.45ms | 4300 | 4890 | 120533 | 7808.71 | 0.0372412 | 9.83811 | 34.1151 | 7.53628 | 0.00983336 | 0.000184667 | 7.79474e-05 | 3(Loss) | true |
