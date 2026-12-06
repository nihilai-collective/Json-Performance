
----
### Canada Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6759.18 | 0.08824 | 8299.94ms | 2251027 | 640 | 5.02672e+07 | 317605 | 0.0509004 | 0.747548 | 4.35292 | 0.704852 | 0.00201396 | 0.074436 | 1.69784e-06 | 1(Win) | true |
| simdjson (ondemand) | 5873.79 | 0.0404049 | 9540.92ms | 2251027 | 640 | 1.39564e+07 | 365479 | 0.219108 | 0.862526 | 4.85418 | 0.690517 | 0.00182811 | 0.0743496 | 1.59649e-06 | 2(Loss) | true |
