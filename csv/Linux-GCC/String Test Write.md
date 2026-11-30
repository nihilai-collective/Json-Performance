
----
### String Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1641.13 | 0.0413341 | 973.544ms | 4215 | 4890 | 5012.3 | 2449.38 | 0.215265 | 3.12547 | 13.5701 | 2.76228 | 0.001312 | 8.36432e-05 | 1.80483e-05 | 1(Win) | true |
| simdjson (reflection) | 1429.74 | 0.038014 | 1015.05ms | 4215 | 320 | 365.523 | 2811.51 | 0.0372215 | 3.58805 | 15.5108 | 3.08565 | 0.00216044 | 6.07948e-05 | 1.4828e-06 | 2(Loss) | true |
| Glaze | 924.123 | 0.0989569 | 1167.07ms | 4215 | 320 | 5928.95 | 4349.79 | 0.0116371 | 5.52021 | 28.0273 | 5.89158 | 0.00532696 | 5.5605e-05 | 7.414e-07 | 3(Loss) | true |
