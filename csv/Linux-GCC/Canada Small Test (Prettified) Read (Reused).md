
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2208.7 | 0.230708 | 1323.1ms | 11579 | 80 | 10643.5 | 4999.6 | 0.0249958 | 2.34883 | 10.576 | 1.94067 | 0.00100181 | 1.51136e-05 | 1.07954e-06 | 1(Win) | true |
| simdjson (ondemand) | 2107.14 | 0.0329614 | 1348.62ms | 11579 | 2560 | 7638.47 | 5240.55 | 0.205706 | 2.46233 | 11.7135 | 1.93376 | 0.00104243 | 4.50708e-05 | 2.76632e-05 | 2(Loss) | true |
