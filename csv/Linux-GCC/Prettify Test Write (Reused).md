
----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4382.16 | 0.0454349 | 8194.59ms | 699405 | 1280 | 6.12166e+06 | 152209 | 0.257665 | 1.1648 | 4.78292 | 1.21761 | 0.00262994 | 0.00115501 | 1.74724e-05 | 1(Win) | true |
| Glaze | 3170.94 | 0.106419 | 5567.14ms | 699405 | 160 | 8.01757e+06 | 210349 | 0.0115922 | 1.60612 | 6.28688 | 1.35566 | 0.00197845 | 0.000984221 | 2.69783e-05 | 2(Loss) | true |
| simdjson (ondemand) | 2459.53 | 0.0901297 | 7802.06ms | 767297 | 1280 | 9.20386e+07 | 297517 | 0.0747126 | 2.04978 | 8.02334 | 1.07902 | 0.0038652 | 0.0947756 | 0.00013095 | 3(Loss) | true |
