
----
### Canada Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 11467.8 | 0.0809056 | 5619.38ms | 5212421 | 640 | 7.87153e+07 | 433472 | 0.0845077 | 0.440874 | 1.95452 | 0.198812 | 0.00211475 | 0.0393859 | 4.35558e-06 | 1(Win) | true |
| simdjson (ondemand) | 9722.5 | 0.196658 | 6550.75ms | 5212421 | 640 | 6.4703e+08 | 511283 | 0.0547639 | 0.520127 | 2.27762 | 0.202779 | 0.00216709 | 0.0394744 | 4.38811e-05 | 2(Loss) | true |
