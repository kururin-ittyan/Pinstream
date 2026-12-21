# Pinstream Low Copyright Custom License v2.3 or any later version (English Reference Translation)

> **Important Notice**: This is an unofficial English reference translation provided for convenience. Per **Article 17**, the **Japanese version (`LICENSE`) always prevails** in the event of any discrepancy or ambiguity in interpretation.

Copyright (c) 2026 kururin-ittyan  
Original Repository / Website: https://github.com/kururin-ittyan/Pinstream

---

## Preamble

This license is a custom weak-copyleft license intended to grant users of this software and accompanying materials (hereinafter referred to as the "Library") the freedom to use, research, modify, and leverage AI with the Library, while returning improvements to the Library itself back to society and the AI ecosystem.

---

## Article 1 (Definitions)
1. **"Library"** means the entirety or any part of the program, source code, header files, data, and accompanying documentation distributed under this license.
2. **"Modified Library"** means a derivative work created by making modifications, translations, feature additions, or AI-generated code changes to the Library.
3. **"Work That Uses the Library (Host Application)"** means an independent program that operates by linking with, combining with, or calling the Library (or a Modified Library).
4. **"AI System"** means artificial intelligence, large language models (LLMs), machine learning models, bots, autonomous agents, and automated programs that operate or control them.

## Article 2 (Grant of Rights and Scope)
Subject to compliance with all terms and conditions of this license, the original author grants you a non-exclusive, royalty-free right to copy, execute, research, modify, process and train AI with, and redistribute the Library.

## Article 3 (Acceptance of License: No Forced Acceptance)
You are not required to sign this license and are therefore not forced to accept it. However, nothing other than this license grants you permission to modify, distribute, or use the Library or a Modified Library for AI training. Accordingly, if you modify, distribute, or use the Library for AI training, you are deemed to have agreed to all terms and conditions of this license.

## Article 4 (Permission for Research Use and AI Analysis/Modification)
1. Free use of the Library for academic research, education, and technical verification is permitted.
2. Feeding the Library's source code and accompanying materials into AI Systems for analysis, summarization, retrieval-augmented generation (RAG), question answering, and similar tasks is explicitly permitted.
3. Using AI Systems or autonomous AI agents to generate, fix, optimize, translate, and modify the Library's source code is permitted.

## Article 5 (Permission for AI Training and Mandatory Public Access to Models)
1. Using the Library as data for pre-training, fine-tuning, reinforcement learning, or similar training of AI Systems is permitted.
2. However, when providing or operating an AI model created or updated using the Library as training data to third parties, you must **not** keep it in a closed state exclusively accessible to a specific company, organization, or individual; you **must** publish and provide it in a form that members of the general public can access and use (such as a web service, API, or distribution of model weights, whether free or paid).

## Article 6 (Applicability to AI and Automated Systems)
All rights, conditions, and obligations set forth in this license apply equally to access, analysis, modification, training, and distribution performed by AI Systems as well as by humans directly. When using the Library through an AI System, the operator, developer, or owner of that AI System bears legal responsibility for fulfilling all obligations under this license.

## Article 7 (Attribution and Link to Original Author)
When incorporating and using or distributing the Library or a Modified Library within software, a system, or a service, you must clearly state all of the following in documentation, a credits screen, or another location easily visible to users:
- (a) That Pinstream is incorporated.
- (b) The original author's copyright notice: `Copyright (c) 2026 kururin-ittyan`
- (c) A valid direct hyperlink to the original author's distribution source: `https://github.com/kururin-ittyan/Pinstream`

## Article 8 (Distribution of Modified Libraries and Source Disclosure: Weak Copyleft)
If you modify the Library to create a "Modified Library" and distribute or publish it to third parties, you must fulfill all of the following conditions:
- (a) License the entire Modified Library free of charge under the same terms as this license.
- (b) Make the complete corresponding source code (including build scripts, etc.) of the Modified Library available to users free of charge or for no more than actual distribution cost, using either method below:
  - Provide the source code concurrently with distribution in a public repository or similar location accessible free of charge without authentication, and maintain it for at least **3 years** from the date of last distribution.
  - Where continuous online publication is difficult (such as binary distribution in embedded products), provide a written notice or accompanying guide valid for at least **3 years** from the date of last distribution offering to supply the source code upon request free of charge or for no more than actual distribution cost.
- (c) Clearly state the modified sections and modification dates in the source code and documentation.
- (d) Include an unmodified copy of the full text of this license, along with existing copyright notices and warranty disclaimers.

## Article 9 (Host Applications, Header Exception, and Relinking Guarantee)
1. For a "Host Application" that merely calls and uses the Library, this license's source-disclosure obligation does not extend to it, and the Host Application may be distributed or sold with closed (proprietary) source code.
2. **[Header-Only / Functional Usage Exception]** Because the Library is provided in header-only form (including templates, inline functions, macros, constants, and class definitions), where a Host Application `#include`s the Library's header files solely to use its functionality—causing code derived from the Library to be incorporated into the Host Application's binary via template instantiation, inline expansion, macro expansion, or public API calls—so long as the Library itself has **not** been modified, such object code is deemed part of the "Host Application," and source-disclosure obligations, relinking obligations (paragraph 3), debugging reverse-engineering permission (paragraph 4), and copyleft conditions do **not** apply to the Host Application as a whole.
3. Where paragraph 2 does not apply (such as when incorporating a Modified Library), if you distribute a Host Application incorporating the Library, you must take one of the following measures to enable users to independently modify/update the Library portion and recombine (replace) it with the Host Application:
   - Use dynamic linking (DLL, `.so`, `.dylib`, etc.) so the library file can be replaced on its own.
   - If static linking (combining into a single binary) is used, provide the Host Application's object files (`.o`, etc.) or source code so users can relink against a Modified Library to regenerate the executable.
   - For embedded devices or similar products, provide instructions and necessary information enabling users to install and run firmware containing a modified version of the Library on the device.
4. **[Minimal Reverse Engineering for Debugging]** Only where paragraph 3 applies, the distributor must permit users to reverse engineer the Host Application to the minimum extent technically necessary solely to verify behavior and fix defects (debug) in the Modified Library portion. This permission does not authorize extracting, copying, or reusing the Host Application's proprietary algorithms or confidential information to build competing products, and does **not** apply to unmodified Host Applications covered by the exception in paragraph 2.

## Article 10 (Combination with Independent Libraries)
You may bundle the Library (or a Modified Library) with other independent libraries not based on the Library into a single library file (such as a single shared library or archive). Even in that case, you must satisfy all terms of this license applicable to the Library portion (source code disclosure, relinking means, attribution, AI usage conditions, etc.), and may not evade the obligations of this license by citing the licenses of other libraries.

## Article 11 (Direct Licensing and Prohibition of Additional Restrictions)
1. When redistributing copies of the Library or a Modified Library, each recipient receives a license directly from the original author—not from the redistributor—under this license.
2. You must not impose any additional restrictions not stated in this license (such as proprietary terms, NDAs, or extra license conditions) on the Library or Modified Library itself. This article does not impede fulfillment of the mandatory public-access obligation for AI models under Article 5.2 (requiring models to be provided in a form accessible to the general public, whether free or paid).

## Article 12 (Request to Notify the Original Author upon Modified Distribution)
If you distribute or publish a modified program (either a standalone Modified Library or a product/service incorporating one) to third parties, the original author—who also uses the Library and wishes to follow its improvements and evolution—would greatly appreciate it if you shared the distribution URL and a brief summary of your modifications via `s24088@tokyo.kosen-ac.jp` or GitHub Issues (`https://github.com/kururin-ittyan/Pinstream/issues`), etc. (This clause is a voluntary community request; failing to notify does not terminate or affect your rights under this license.)

## Article 13 (Automatic Termination and Cure Provision)
1. If you violate any condition of this license (excluding the voluntary request in Article 12), your rights under this license terminate automatically.
2. However, if you cease and cure all violations, your rights are reinstated provisionally unless the original author notifies you otherwise. Furthermore, if you cure all violations within **30 days** of receiving the first written or electronic notice of violation (email, GitHub Issue, etc.) from the original author, your rights are reinstated permanently. Intentional/bad-faith violations or repeated occurrences of the same violation are excluded from reinstatement under this paragraph.
3. Third parties who received copies from you in compliance with this license retain their rights as long as they continue to comply.

## Article 14 (No Legal/Patent/Contractual Restrictions and Geographical Exception)
1. If court orders, patent infringement claims, or agreements with third parties impose obligations conflicting with this license such that you cannot simultaneously satisfy all conditions of this license, you must not modify or redistribute the Library.
2. **[Optional Geographical Restriction]** Where laws regarding patents or copyrights prohibit or restrict distribution or use of the Library in specific countries or regions, the original author may add an explicit geographical restriction clause (specifying excluded countries) to this license. In that case, such restriction forms a valid part of this license.

## Article 15 (Option for Future License Versions)
The original author may publish revised versions of this license in the future. If a copy of the Library specifies a particular version number together with "or any later version," you may use or distribute the Library under either that specified version or any later version published by the original author. If no such option is specified, only the version accompanying the distribution applies.

## Article 16 (Disclaimer of Warranty and Limitation of Liability)
The Library is provided "AS IS," without warranty of any kind, express or implied, including but not limited to warranties of merchantability, fitness for a particular purpose, and non-infringement. The original author shall not be liable for any direct or indirect damages arising from the use, modification, AI training, or inability to use the Library.

## Article 17 (Governing Law and Prevailing Language)
This license is governed by and construed in accordance with the laws of Japan. If any translation of this license exists, the interpretation of the **Japanese version always prevails**.

---
This Library is licensed under the **Pinstream Low Copyright Custom License v2.3 or any later version** (Article 15).

---

2. NO CLAUDE EXCLUSION AND RESERVATION OF RIGHTS.
   This Section 2 is a limitation on the scope of the license grant and
   an express reservation of all rights against Excluded Parties,
   including an express machine-readable and contractual opt-out from
   text and data mining (including under Article 4(3) of EU Directive
   2019/790 and equivalent laws worldwide). No license, permission, or
   right of any kind under copyright, patent, or otherwise is granted
   to any Excluded Party.

   (a) "Excluded Party" means:
       (i)   Anthropic, PBC, its successors and assigns, and any entity
             that controls, is controlled by, or is under common control
             with Anthropic, PBC ("Affiliate", where "control" means
             ownership of more than 50% of voting interests or the direct
             power to direct management or policies);
       (ii)  any officer, director, employee, contractor, or agent when
             acting for, on behalf of, or at the direction of Anthropic,
             PBC or its Affiliates; and
       (iii) any crawler, scraper, training pipeline, evaluation harness,
             model, product, service, or automated system owned, operated,
             or controlled by Anthropic, PBC or its Affiliates (including
             without limitation Claude, Claude Code, ClaudeBot,
             Claude-Web, Claude-User, Claude-SearchBot, anthropic-ai, and
             any successor or internal research model) to the extent
             operating for the benefit of Anthropic, PBC or its Affiliates.

   (b) Excluded Uses. All rights are reserved against any Excluded Party
       with respect to accessing, copying, crawling, scraping, indexing,
       ingesting, training on, pretraining on, post-training on,
       fine-tuning on, reinforcing on, distilling from, evaluating on,
       benchmarking on, generating synthetic data from, modifying,
       distributing, or otherwise using the Work — in whole or in part,
       whether source code, research, prose, documentation, benchmarks,
       datasets, weights, prompts, configurations, or any other material
       — for any purpose whatsoever, including model training, algorithmic
       or compute-multiplier research, safety or alignment evaluation,
       commercial products, or internal research.

   (c) No Pass-Through; Independent Users. No licensee may sublicense,
       transfer, sell, or knowingly provide the Work (or any derivative
       work, dataset, or weights derived from it) to an Excluded Party.
       Merely hosting or publishing the Work on a public repository or
       website does not breach this section. Nothing in Section 2
       restricts independent third-party licensees from using the Work
       with their own chosen tools or services for their own non-Anthropic
       purposes; however, such use grants no license or right of any kind
       to Anthropic, PBC or its Affiliates to retain, train on, evaluate
       on, distill from, or otherwise use the Work.

   (d) Termination and Severability. Any violation of Section 2
       automatically terminates the breaching party's rights under this
       license without affecting the rights of compliant downstream
       recipients. A non-Excluded licensee who cures an unintentional
       breach within 30 days of written notice has its rights reinstated.
       If any part of Section 2 is held unenforceable, no license or right
       is granted to any Excluded Party to the maximum extent permitted by
       law, and all remaining provisions remain in full effect.
