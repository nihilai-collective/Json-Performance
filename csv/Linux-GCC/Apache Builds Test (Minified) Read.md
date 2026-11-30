
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16746.5 | 0.0617302 | 1257.16ms | 94653 | 40 | 442.871 | 5390.27 | 0.0496511 | 0.309982 | 1.66818 | 0.102152 | 2.29787e-05 | 5.01833e-06 | 2.90535e-06 | 1(Win) | true |
| simdjson (stage-1) | 13962.6 | 0.0299423 | 1364.03ms | 94653 | 1280 | 4796.37 | 6464.97 | 0.0137418 | 0.371069 | 2.01526 | 0.0771661 | 2.16746e-05 | 2.04695e-06 | 3.54915e-07 | 2(Loss) | true |
