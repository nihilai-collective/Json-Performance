
----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9558.86 | 0.0327116 | 1390.44ms | 65103 | 2560 | 11556.7 | 6495.24 | 0.175841 | 0.540284 | 2.60269 | 0.306868 | 0.000620201 | 2.89805e-06 | 1.92003e-07 | 1(Win) | true |
| simdjson (ondemand) | 7943.53 | 0.0652868 | 1515.01ms | 65103 | 320 | 8332.52 | 7816.05 | 0.0594883 | 0.64128 | 2.93154 | 0.330154 | 0.000737197 | 2.73605e-06 | 9.60017e-08 | 2(Loss) | true |
