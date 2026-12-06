
----
### Canada Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9353.44 | 0.218662 | 7072ms | 5373214 | 80 | 1.14805e+08 | 547851 | 0.0499612 | 0.543543 | 2.4702 | 0.318191 | 0.000935218 | 0.0587191 | 4.75972e-06 | 1(Win) | true |
| simdjson (ondemand) | 8634.91 | 0.0553283 | 7651.25ms | 5373214 | 320 | 3.44983e+07 | 593440 | 0.0580572 | 0.588009 | 2.71671 | 0.322384 | 0.000958559 | 0.0588055 | 3.45115e-06 | 2(Loss) | true |
