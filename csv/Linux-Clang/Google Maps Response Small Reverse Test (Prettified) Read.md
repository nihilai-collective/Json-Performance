
----
### Google Maps Response Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1510.05 | 0.0902232 | 1315.87ms | 9378 | 40 | 1142.17 | 5922.68 | 0.00604983 | 3.43591 | 14.6677 | 2.8858 | 0.00596076 | 1.59949e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 1485.27 | 0.0579962 | 1319.34ms | 9378 | 2560 | 31221 | 6021.49 | 0.0326996 | 3.4696 | 15.8621 | 2.8367 | 0.00575237 | 1.7661e-05 | 5.16501e-06 | 2(Loss) | true |
