
----
### Marine IK Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3177.44 | 0.102478 | 7005.96ms | 1834197 | 640 | 2.03693e+08 | 550514 | 0.128578 | 0.956423 | 1(Win) | true |
| simdjson (ondemand) | 2387.43 | 0.0911095 | 9353.64ms | 1834197 | 40 | 1.78246e+07 | 732682 | 0.125068 | 1.27292 | 2(Loss) | true |
