
----
### Discord Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2163.73 | 0.0269422 | 3522.59ms | 56369 | 2560 | 114705 | 24844.9 | 0.0274943 | 2.36365 | 11.5799 | 2.16333 | 0.00519385 | 1.46011e-05 | 7.42873e-06 | 1(Win) | true |
| simdjson (ondemand) | 1499.53 | 0.13632 | 4606.86ms | 56369 | 160 | 382129 | 35849.7 | 0.0718284 | 3.40067 | 15.914 | 2.5661 | 0.00644592 | 5.2112e-06 | 9.97889e-07 | 2(Loss) | true |
