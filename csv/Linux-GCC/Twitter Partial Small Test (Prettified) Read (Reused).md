
----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 6972.76 | 0.043578 | 766.184ms | 3808 | 2560 | 131.874 | 520.825 | 0.269453 | 0.795387 | 3.16675 | 0.384454 | 0.000264349 | 1.60025e-05 | 7.38577e-06 | 1(Win) | true |
| Jsonifier | 6950.41 | 0.146795 | 768.513ms | 3808 | 80 | 47.0633 | 522.5 | 0.254233 | 0.797157 | 3.16675 | 0.384454 | 0.000265888 | 1.31303e-05 | 0 | 2(Loss) | true |
| simdjson (ondemand) | 6843.88 | 0.233618 | 768.137ms | 3808 | 30 | 46.1023 | 530.633 | 0.277165 | 0.810049 | 3.25263 | 0.31959 | 0.000752801 | 3.5014e-05 | 0 | 3(Loss) | true |
| simdjson (reflection) | 6748.13 | 0.137903 | 768.642ms | 3808 | 80 | 44.0619 | 538.163 | 0.0162617 | 0.818445 | 3.24475 | 0.324317 | 0.000275735 | 0 | 0 | 4(Loss) | true |
| Glaze | 3561.65 | 0.0352346 | 817.855ms | 3808 | 1280 | 165.212 | 1019.64 | 0.156062 | 1.50428 | 6.53151 | 1.19433 | 0.000444172 | 8.00125e-06 | 2.66708e-06 | 5(Loss) | true |
