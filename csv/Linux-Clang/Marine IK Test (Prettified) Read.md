
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13700.5 | 0.112359 | 6634.62ms | 7351818 | 160 | 5.28997e+07 | 511751 | 0.0402567 | 0.368861 | 1.60714 | 0.0869614 | 0.00231959 | 0.0211681 | 0.000145966 | 1(Win) | true |
| simdjson (stage-1) | 13385.9 | 0.209872 | 6731.54ms | 7351818 | 40 | 4.83355e+07 | 523780 | 0.0147019 | 0.380677 | 1.58986 | 0.0660413 | 0.00128375 | 0.0211917 | 0.000121586 | 2(Loss) | true |
