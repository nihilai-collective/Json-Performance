
----
### Canada Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8456.35 | 0.0876414 | 7586.67ms | 5212421 | 640 | 1.69868e+08 | 587837 | 0.0737902 | 0.59746 | 2.52179 | 0.32712 | 0.00212295 | 0.0590519 | 1.53207e-05 | 1(Win) | true |
| simdjson (ondemand) | 8064.14 | 0.111628 | 7952.44ms | 5212421 | 320 | 1.51515e+08 | 616427 | 0.0195357 | 0.625881 | 2.77436 | 0.331073 | 0.00178012 | 0.0591491 | 3.68111e-06 | 2(Loss) | true |
