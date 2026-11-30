
----
### Random Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4087 | 0.0788003 | 908.409ms | 8150 | 160 | 359.321 | 1901.75 | 0.0249708 | 1.2632 | 5.63804 | 0.93816 | 0.000678681 | 2.30061e-05 | 6.90184e-06 | 1(Win) | true |
| simdjson (ondemand) | 3348.73 | 0.049729 | 948.626ms | 8150 | 640 | 852.619 | 2321.02 | 0.0877271 | 1.5533 | 6.43313 | 0.986258 | 0.00200192 | 1.39954e-05 | 0 | 2(Loss) | true |
