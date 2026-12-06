
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2413.06 | 0.0243673 | 1728.56ms | 25388 | 4890 | 29231 | 10033.7 | 0.121571 | 2.12324 | 9.47289 | 1.64458 | 0.00313935 | 1.12125e-05 | 2.26344e-06 | 1(Win) | true |
| simdjson (ondemand) | 2102.82 | 0.0226137 | 1875.41ms | 25388 | 4890 | 33151.7 | 11514 | 0.00894988 | 2.44097 | 10.1244 | 1.68028 | 0.00376577 | 1.47003e-05 | 4.22885e-06 | 2(Loss) | true |
