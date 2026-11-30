
----
### Discord Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2281.84 | 0.0269305 | 3399.07ms | 56369 | 1280 | 51524.3 | 23558.9 | 0.0742008 | 2.21921 | 11.4428 | 2.15423 | 0.00329589 | 1.4511e-05 | 8.81469e-06 | 1(Win) | true |
| simdjson (ondemand) | 1507.79 | 0.0677163 | 4598.8ms | 56369 | 320 | 186523 | 35653.2 | 0.0729854 | 3.36144 | 15.9182 | 2.56682 | 0.00951781 | 1.31389e-05 | 7.8168e-06 | 2(Loss) | true |
