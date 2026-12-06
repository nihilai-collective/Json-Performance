
----
### Canada Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6343.61 | 0.101299 | 8821.49ms | 2251027 | 320 | 3.76052e+07 | 338411 | 0.00115613 | 0.796735 | 4.44414 | 0.70486 | 0.00214936 | 0.0745417 | 1.98659e-06 | 1(Win) | true |
| simdjson (ondemand) | 5578.14 | 0.0569562 | 5020.43ms | 2251027 | 640 | 3.075e+07 | 384850 | 0.234489 | 0.916017 | 4.83619 | 0.690512 | 0.00190866 | 0.0743001 | 7.73258e-07 | 2(Loss) | true |
