
----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7390.21 | 0.0826203 | 7101.03ms | 2090234 | 320 | 1.58928e+07 | 269735 | 0.099005 | 0.682608 | 3.18839 | 0.436402 | 0.00661783 | 0.0506282 | 2.97066e-06 | 1(Win) | true |
| simdjson (ondemand) | 6992.42 | 0.0582098 | 7485.35ms | 2090234 | 1280 | 3.52482e+07 | 285080 | 0.129186 | 0.722244 | 3.6662 | 0.418389 | 0.00286472 | 0.0507919 | 1.98954e-06 | 2(Loss) | true |
