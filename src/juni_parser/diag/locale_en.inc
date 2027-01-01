#if LOCALIZE_ParserDiagClass

X(Info, "Info")
X(Note, "Note")
X(Suggest, "Suggestion")
X(Warn, "Warning")
X(Error, "Error")
X(Panic, "Panic")

#elif LOCALIZE_ParserDiag

X(Info_Generic, XV(message))
X(Note_Generic, XV(message))
X(Suggest_Generic, XV(message))
X(Warn_Generic, XV(message))
X(Error_Generic, XV(message))
X(Panic_Generic, XV(message))

X(Warn_RedundantQualifier, "redundant qualifier: ",XV(subject))
X(Error_UnexpectedType, "unexpected type: ",XV(subject))

#endif
