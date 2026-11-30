
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14379 | 0.0847033 | 6317.09ms | 7351818 | 320 | 5.4586e+07 | 487602 | 0.084848 | 0.35132 | 1.54566 | 0.0821143 | 0.00225343 | 0.0211599 | 0.000123004 | 1(Win) | true |
| simdjson (stage-1) | 14271.4 | 0.106828 | 6385.03ms | 7351818 | 80 | 2.20351e+07 | 491280 | 0.206987 | 0.357586 | 1.7809 | 0.0660418 | 0.00105402 | 0.0211873 | 1.47157e-05 | 2(Loss) | true |
