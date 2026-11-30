
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2672.43 | 0.0187433 | 4601.38ms | 108313 | 2560 | 134363 | 38652.2 | 0.0273952 | 1.88658 | 7.86705 | 1.60519 | 0.0026207 | 1.74227e-05 | 1.13531e-05 | 1(Win) | true |
| Glaze | 2217.42 | 0.0703067 | 5409.55ms | 108313 | 320 | 343249 | 46583.5 | 0.184167 | 2.27773 | 10.0504 | 1.92537 | 0.0032188 | 2.13502e-05 | 1.31852e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1997.48 | 0.0729998 | 5951.58ms | 108313 | 30 | 42752.3 | 51712.8 | 0.000966889 | 2.53245 | 11.169 | 1.95969 | 0.00317844 | 4.70858e-05 | 3.87765e-05 | 3(Loss) | true |
| simdjson (reflection) | 1742.92 | 0.0274418 | 6657.11ms | 108313 | 2560 | 677125 | 59265.6 | 0.143 | 2.87208 | 12.7489 | 1.84583 | 0.00161715 | 1.27812e-05 | 6.43751e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1489.65 | 0.0237084 | 7689.13ms | 108313 | 4890 | 1.32162e+06 | 69342.1 | 0.182976 | 3.36653 | 14.6819 | 2.50007 | 0.00273249 | 2.82583e-05 | 1.60143e-05 | 5(Loss) | true |
