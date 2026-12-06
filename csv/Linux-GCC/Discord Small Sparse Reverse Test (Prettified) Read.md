
----
### Discord Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4033.53 | 0.0512488 | 880.679ms | 6701 | 4890 | 3223.93 | 1584.36 | 0.120441 | 1.30469 | 5.76198 | 0.960902 | 0.000472505 | 1.44654e-05 | 2.0752e-06 | 1(Win) | true |
| simdjson (ondemand) | 2952.08 | 0.0664228 | 932.877ms | 6701 | 2560 | 5292.94 | 2164.77 | 0.23651 | 1.77087 | 7.77003 | 1.23967 | 0.00180057 | 2.66984e-05 | 1.0726e-05 | 2(Loss) | true |
