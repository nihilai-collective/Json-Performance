
----
### Marine IK Reverse Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 10634.7 | 0.216039 | 220.656ms | 24893 | 30 | 697.734 | 2232.3 | 0.436426 | 0.22985 | 1(Win) | true |
| Glaze | 3455.39 | 0.238598 | 716.092ms | 24579 | 1280 | 335335 | 6783.72 | 0.332937 | 0.713555 | 2(Loss) | true |
| simdjson (reflection) | 519.991 | 0.344926 | 4527.75ms | 24893 | 160 | 3.96766e+06 | 45654.3 | 0.0489719 | 4.75736 | 3(Loss) | true |
