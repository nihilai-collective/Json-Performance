
----
### Marine IK Reverse Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1801.94 | 0.0808435 | 6471.39ms | 1922245 | 160 | 1.0823e+08 | 1.01735e+06 | 0.00489716 | 2.80018 | 11.2029 | 1.57993 | 0.00546774 | 0.0583238 | 0.000317539 | 1(Win) | true |
| simdjson (reflection) | 1346.45 | 0.0896168 | 8627.96ms | 1922245 | 80 | 1.19099e+08 | 1.36151e+06 | 0.02652 | 3.74448 | 13.5128 | 1.13444 | 0.00917283 | 0.0502693 | 0.000153785 | 2(Loss) | true |
| Glaze | 975.335 | 0.190282 | 5574.25ms | 1833577 | 160 | 1.86211e+09 | 1.79286e+06 | 0.0441628 | 5.13724 | 16.0487 | 1.05284 | 0.000991085 | 0.0498774 | 0.000153058 | 3(Loss) | true |
