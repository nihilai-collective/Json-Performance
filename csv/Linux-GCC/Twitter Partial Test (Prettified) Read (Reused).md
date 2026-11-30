
----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 9644.28 | 0.0363506 | 7134.68ms | 631514 | 2560 | 1.31914e+06 | 62447.2 | 0.00609677 | 0.523344 | 2.66286 | 0.305015 | 0.000772752 | 1.1695e-05 | 1.01294e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 9606.64 | 0.0292803 | 7161.77ms | 631514 | 4890 | 1.64771e+06 | 62691.9 | 0.00995888 | 0.524583 | 2.66286 | 0.305015 | 0.00077733 | 2.62945e-06 | 1.88789e-06 | 2(Loss) | true |
| simdjson (ondemand) | 8442.38 | 0.0324533 | 8043.7ms | 631514 | 320 | 171516 | 71337.6 | 0.0513054 | 0.598706 | 3.00653 | 0.285462 | 0.000696803 | 1.19158e-05 | 2.74143e-06 | 3(Loss) | true |
| simdjson (reflection) | 8231.29 | 0.0213085 | 8194.51ms | 631514 | 4890 | 1.18863e+06 | 73167 | 0.0240399 | 0.612901 | 2.9987 | 0.287522 | 0.000729617 | 1.33088e-05 | 3.69903e-06 | 4(Loss) | true |
| Glaze | 3878.62 | 0.0504192 | 8388.83ms | 631514 | 40 | 245167 | 155276 | 0.0458059 | 1.30299 | 5.8245 | 0.955179 | 0.00133936 | 1.18762e-06 | 5.14636e-07 | 5(Loss) | true |
