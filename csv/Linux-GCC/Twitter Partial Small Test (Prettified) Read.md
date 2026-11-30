
----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 6682.17 | 0.222445 | 771.701ms | 3808 | 40 | 58.4609 | 543.475 | 0.0076673 | 0.826215 | 3.26891 | 0.408876 | 0.000262605 | 0 | 0 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 6631.38 | 0.131357 | 770.61ms | 3808 | 80 | 41.3986 | 547.638 | 0.0296641 | 0.831782 | 3.30882 | 0.332458 | 0.000636817 | 3.28256e-06 | 0 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 6615.07 | 0.116179 | 770.421ms | 3808 | 80 | 32.5441 | 548.987 | 0.331247 | 0.819141 | 3.26891 | 0.408876 | 0.000262605 | 3.28256e-06 | 0 | 2(Tie) | true |
| simdjson (reflection) | 6583.67 | 0.0782793 | 769.825ms | 3808 | 320 | 59.6627 | 551.606 | 0.127871 | 0.837241 | 3.29254 | 0.33666 | 0.000269991 | 8.20641e-06 | 8.20641e-07 | 4(Loss) | true |
| Glaze | 3557.97 | 0.0582454 | 817.19ms | 3808 | 4890 | 1728.31 | 1020.69 | 0.00956627 | 1.50453 | 6.58515 | 1.20747 | 0.000278769 | 2.27698e-05 | 1.13849e-05 | 5(Loss) | true |
