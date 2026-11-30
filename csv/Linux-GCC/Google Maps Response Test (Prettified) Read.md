
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14704.5 | 0.0403669 | 877.698ms | 25388 | 320 | 141.37 | 1646.56 | 0.0582994 | 0.359089 | 1.85158 | 0.103277 | 4.48046e-05 | 8.00083e-06 | 0 | 1(Win) | true |
| simdjson (stage-1) | 14034 | 0.0491033 | 885.897ms | 25388 | 2560 | 1837.2 | 1725.23 | 0.00819569 | 0.374908 | 1.97822 | 0.0768869 | 4.67895e-05 | 4.81588e-06 | 6.00062e-07 | 2(Loss) | true |
