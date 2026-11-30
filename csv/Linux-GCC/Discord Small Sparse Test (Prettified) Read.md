
----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5519.37 | 0.109042 | 831.185ms | 6701 | 160 | 255.038 | 1157.84 | 0.0706634 | 0.966086 | 4.2807 | 0.61752 | 0.000149231 | 9.32697e-06 | 0 | 1(Win) | true |
| simdjson (ondemand) | 4799.52 | 0.0777866 | 852.172ms | 6701 | 640 | 686.551 | 1331.5 | 0.214385 | 1.10572 | 4.72601 | 0.616923 | 0.000181876 | 1.56227e-05 | 6.99522e-07 | 2(Loss) | true |
