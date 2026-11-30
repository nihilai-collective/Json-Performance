
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16854.3 | 0.0470094 | 4312.25ms | 631514 | 320 | 90295.1 | 35733.3 | 0.0153632 | 0.30011 | 1.69236 | 0.0983938 | 2.61227e-05 | 3.21648e-07 | 6.9278e-08 | 1(Win) | true |
| simdjson (stage-1) | 15165.5 | 0.0330303 | 4708.5ms | 631514 | 2560 | 440468 | 39712.3 | 0.00500303 | 0.336698 | 1.59421 | 0.0666637 | 2.43964e-05 | 3.17998e-06 | 6.7113e-07 | 2(Loss) | true |
