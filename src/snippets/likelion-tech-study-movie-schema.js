// graphQL의 스키마를 작성하는 부분 : GraphQL query language(it's not programming language)
const typeDefs = gql`
  type User {
    id: ID!
    firstName: String!
    lastName: String!
    """
    Is the sum of firstName + lastName as a string
    """
    fullName: String!
  }
  """
  Tweet object represents a resource for  a Tweet
  """
  type Tweet {
    id: ID!
    text: String!
    author: User
  }
