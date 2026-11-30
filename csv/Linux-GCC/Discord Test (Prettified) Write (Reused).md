
----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18470.5 | 0.0349153 | 1225.56ms | 94370 | 2560 | 7409.42 | 4872.55 | 0.0145046 | 0.27588 | 0.854127 | 0.130889 | 0.000163105 | 4.25519e-06 | 1.45703e-06 | 1(Win) | true |
| Glaze | 7099.05 | 0.0423085 | 2013.14ms | 94370 | 2560 | 73648.2 | 12677.5 | 0.0432886 | 0.712939 | 3.60407 | 0.605966 | 0.000287817 | 1.39453e-05 | 7.48384e-06 | 2(Loss) | true |
| simdjson (reflection) | 514.573 | 0.230407 | 9377.74ms | 94370 | 1280 | 2.07862e+08 | 174899 | 0.0926797 | 9.67514 | 38.791 | 7.53269 | 0.0224695 | 0.0090922 | 0.000183843 | 3(Loss) | true |
