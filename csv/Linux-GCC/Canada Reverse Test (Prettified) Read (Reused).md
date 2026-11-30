
----
### Canada Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2038.32 | 0.115603 | 8824.47ms | 5212421 | 80 | 6.35856e+08 | 2.43875e+06 | 0.168035 | 2.47789 | 10.9391 | 2.06441 | 0.0100148 | 0.0907329 | 0.000733306 | 1(Win) | true |
| simdjson (ondemand) | 1812.32 | 0.296247 | 9757.81ms | 5212421 | 40 | 2.64105e+09 | 2.74286e+06 | 0.103934 | 2.7854 | 12.6015 | 2.16741 | 0.0100459 | 0.111075 | 0.00191339 | 2(Loss) | true |
