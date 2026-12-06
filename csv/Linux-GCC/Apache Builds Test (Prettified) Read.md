
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15908.3 | 0.182729 | 1464.28ms | 124597 | 80 | 14903 | 7469.36 | 0.023602 | 0.325113 | 1.68018 | 0.0881242 | 1.79579e-05 | 1.50485e-06 | 1.00323e-07 | 1(Win) | true |
| simdjson (stage-1) | 14716.3 | 0.0472684 | 1519.83ms | 124597 | 30 | 436.999 | 8074.37 | 0.000825651 | 0.351937 | 1.8435 | 0.0692473 | 2.19374e-05 | 1.60518e-06 | 0 | 2(Loss) | true |
